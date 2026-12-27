module;

#include <boost/asio.hpp>

module ile;
import cpx;

// just so that clangd not complaining on mac
static boost::asio::awaitable<void> foo [[maybe_unused]] (ile::ConnectionPool &pool) {
    auto [conn, release] = co_await pool.acquire();
    cpx::defer _         = release;
}

auto ile::Repository::get_dashboard_data(const Employee &employee) -> boost::asio::awaitable<DashboardData> {
    auto [conn, release] = co_await reader.acquire();
    cpx::defer _         = release;

    const auto role   = static_cast<long long>(employee.role);
    using ScopeParams = std::tuple<long long, std::string_view, long long, long long, long long>;
    const ScopeParams scope_params{role, employee.nik, role, employee.branch_id, role};

    using SummaryRow = std::tuple<long long, long long, long long, long long, long long, long long>;
    cpx::sql::Statement<ScopeParams, SummaryRow> summary_stmt = {
        R"sql(
            SELECT
                COUNT(*),
                COALESCE(SUM(CASE WHEN type = 0 THEN 1 ELSE 0 END), 0),
                COALESCE(SUM(CASE WHEN type = 0 THEN total ELSE 0 END), 0),
                COALESCE(SUM(CASE WHEN type = 1 THEN 1 ELSE 0 END), 0),
                COALESCE(SUM(CASE WHEN type = 1 THEN total ELSE 0 END), 0),
                COALESCE(SUM(CASE
                    WHEN t.status NOT IN (2, 3)
                     AND EXISTS (
                         SELECT 1
                         FROM transaction_items AS item
                         WHERE item.transaction_id = t.id
                     )
                    THEN 1 ELSE 0
                END), 0)
            FROM transactions AS t
            WHERE date(t.transaction_date) = date('now', 'localtime')
              AND (
                    (? = 0 AND t.employee_id = (SELECT id FROM employees WHERE nik = ?))
                 OR (? = 1 AND t.branch_id = ?)
                 OR (? IN (2, 3))
              )
        )sql",
        scope_params,
    };

    DashboardData data;
    auto          summary_rows = conn(summary_stmt);
    if (summary_rows.is_done())
        throw std::runtime_error("dashboard transaction summary query returned no row");
    std::tie(
        data.transactions_today,
        data.purchases_today,
        data.purchase_total_today,
        data.sales_today,
        data.sale_total_today,
        data.pending_transactions_today
    ) = summary_rows.get();

    using EmptyParams                                              = std::tuple<>;
    using CountRow                                                 = std::tuple<long long>;
    cpx::sql::Statement<EmptyParams, CountRow> employee_count_stmt = {
        "SELECT COUNT(*) FROM employees",
        {},
    };
    auto employee_count_rows = conn(employee_count_stmt);
    if (!employee_count_rows.is_done())
        std::tie(data.total_employees) = employee_count_rows.get();

    cpx::sql::Statement<EmptyParams, CountRow> branch_count_stmt = {
        "SELECT COUNT(*) FROM branches",
        {},
    };
    auto branch_count_rows = conn(branch_count_stmt);
    if (!branch_count_rows.is_done()) {
        std::tie(data.total_branches) = branch_count_rows.get();
        // The current schema has no branch status column, so all stored branches are active.
        data.active_branches          = data.total_branches;
    }

    cpx::sql::Statement<ScopeParams, CountRow> scheduled_stmt = {
        R"sql(
            -- The current schema has no shift table; treat each in-scope employee as scheduled today.
            SELECT COUNT(*)
            FROM employees AS e
            WHERE (
                    (? = 0 AND e.nik = ?)
                 OR (? = 1 AND e.branch_id = ?)
                 OR (? IN (2, 3))
            )
        )sql",
        scope_params,
    };
    auto scheduled_rows = conn(scheduled_stmt);
    if (!scheduled_rows.is_done())
        std::tie(data.scheduled_employees) = scheduled_rows.get();

    using AttendanceSummaryRow                                                     = std::tuple<long long, long long>;
    cpx::sql::Statement<ScopeParams, AttendanceSummaryRow> attendance_summary_stmt = {
        R"sql(
            -- Until shift schedules exist, check-ins after 09:00 are counted as late.
            SELECT
                COUNT(DISTINCT a.employee_id),
                COUNT(DISTINCT CASE WHEN a.time > '09:00:00' THEN a.employee_id END)
            FROM attendances AS a
            JOIN employees AS e ON e.id = a.employee_id
            WHERE a.date = date('now', 'localtime')
              AND a.type = 0
              AND (
                    (? = 0 AND e.nik = ?)
                 OR (? = 1 AND e.branch_id = ?)
                 OR (? IN (2, 3))
              )
        )sql",
        scope_params,
    };
    auto attendance_summary_rows = conn(attendance_summary_stmt);
    if (!attendance_summary_rows.is_done())
        std::tie(data.present_employees, data.late_checkins) = attendance_summary_rows.get();
    data.missing_checkins = std::max(0LL, data.scheduled_employees - data.present_employees);

    using ActivityRow                                                       = std::tuple<long long, long long>;
    cpx::sql::Statement<ScopeParams, ActivityRow> transaction_activity_stmt = {
        R"sql(
            WITH RECURSIVE days(days_ago) AS (
                SELECT 0
                UNION ALL
                SELECT days_ago + 1 FROM days WHERE days_ago < 6
            )
            SELECT days.days_ago, COUNT(t.id)
            FROM days
            LEFT JOIN transactions AS t
              ON date(t.transaction_date) = date('now', 'localtime', printf('-%d days', days.days_ago))
             AND (
                    (? = 0 AND t.employee_id = (SELECT id FROM employees WHERE nik = ?))
                 OR (? = 1 AND t.branch_id = ?)
                 OR (? IN (2, 3))
             )
            GROUP BY days.days_ago
            ORDER BY days.days_ago DESC
        )sql",
        scope_params,
    };
    auto transaction_activity_rows = conn(transaction_activity_stmt);
    transaction_activity_rows.for_each([&](long long days_ago, long long count) {
        data.transaction_activity[static_cast<std::size_t>(6 - days_ago)] = count;
    });

    cpx::sql::Statement<ScopeParams, ActivityRow> attendance_activity_stmt = {
        R"sql(
            WITH RECURSIVE days(days_ago) AS (
                SELECT 0
                UNION ALL
                SELECT days_ago + 1 FROM days WHERE days_ago < 6
            )
            SELECT days.days_ago, COUNT(a.employee_id)
            FROM days
            LEFT JOIN attendances AS a
              ON a.date = date('now', 'localtime', printf('-%d days', days.days_ago))
             AND a.type = 0
             AND (
                    (? = 0 AND a.employee_id = (SELECT id FROM employees WHERE nik = ?))
                 OR (? = 1 AND a.employee_id IN (SELECT id FROM employees WHERE branch_id = ?))
                 OR (? IN (2, 3))
             )
            GROUP BY days.days_ago
            ORDER BY days.days_ago DESC
        )sql",
        scope_params,
    };
    auto attendance_activity_rows = conn(attendance_activity_stmt);
    attendance_activity_rows.for_each([&](long long days_ago, long long count) {
        data.attendance_activity[static_cast<std::size_t>(6 - days_ago)] = count;
    });

    using CheckInParams                                                  = std::tuple<std::string_view>;
    using CheckInRow                                                     = std::tuple<std::string_view>;
    cpx::sql::Statement<CheckInParams, CheckInRow> personal_checkin_stmt = {
        R"sql(
            SELECT a.time
            FROM attendances AS a
            JOIN employees AS e ON e.id = a.employee_id
            WHERE e.nik = ?
              AND a.date = date('now', 'localtime')
              AND a.type = 0
            ORDER BY a.time
            LIMIT 1
        )sql",
        {employee.nik},
    };
    auto personal_checkin_rows = conn(personal_checkin_stmt);
    if (!personal_checkin_rows.is_done()) {
        std::string check_in_time;
        std::tie(check_in_time)     = personal_checkin_rows.get();
        data.employee_checked_in    = true;
        data.employee_check_in_time = std::move(check_in_time);
    }

    co_return data;
}
