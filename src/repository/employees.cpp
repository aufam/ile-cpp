module;

#include <boost/asio.hpp>
#include <stdexcept>
#include <string>
#include <string_view>
#include <tuple>
#include <vector>

module ile;
import cpx;

static auto require_employee_admin(const ile::Employee &actor) -> void {
    if (actor.role != ile::Role::Management && actor.role != ile::Role::HR)
        throw std::invalid_argument("employee management is only available to Management and HR");
}

static auto employee_role_name(ile::Role role) -> std::string {
    switch (role) {
    case ile::Role::BranchStaff: return "Branch Staff";
    case ile::Role::BranchLeader: return "Branch Leader";
    case ile::Role::Management: return "Management";
    case ile::Role::HR: return "HR";
    }
    return "Unknown";
}

static auto validate_role_branch(ile::Role role, long long branch_id) -> void {
    if (role != ile::Role::BranchStaff && role != ile::Role::BranchLeader && role != ile::Role::Management &&
        role != ile::Role::HR)
        throw std::invalid_argument("select a valid employee role");
    const bool branch_role = role == ile::Role::BranchStaff || role == ile::Role::BranchLeader;
    if (branch_role && branch_id <= 0)
        throw std::invalid_argument("select a branch for Branch Staff or Branch Leader");
    if (!branch_role && branch_id != 0)
        throw std::invalid_argument("Management and HR accounts do not belong to a branch");
}

static auto ensure_leader_slot(ile::Repository::Connection &conn, long long branch_id, long long employee_id) -> void {
    using BranchParams                                = std::tuple<long long>;
    using LeaderRow                                   = std::tuple<long long>;
    cpx::sql::Statement<BranchParams, LeaderRow> stmt = {
        "SELECT COALESCE(leader_id, 0) FROM branches WHERE id = ?",
        {branch_id},
    };
    auto rows = conn(stmt);
    if (rows.is_done())
        throw std::invalid_argument("branch not found");
    long long leader_id = 0;
    std::tie(leader_id) = rows.get();
    rows.next();
    if (leader_id != 0 && leader_id != employee_id)
        throw std::invalid_argument("this branch already has a Branch Leader");
}

static auto ensure_another_employee_admin(ile::Repository::Connection &conn, long long employee_id) -> void {
    using Params                          = std::tuple<long long>;
    using Row                             = std::tuple<long long>;
    cpx::sql::Statement<Params, Row> stmt = {
        "SELECT COUNT(*) FROM employees WHERE is_active = 1 AND role IN (2, 3) AND id != ?",
        {employee_id},
    };
    auto rows = conn(stmt);
    if (rows.is_done())
        throw std::runtime_error("could not check employee administrator accounts");
    long long other_admins = 0;
    std::tie(other_admins) = rows.get();
    rows.next();
    if (other_admins == 0)
        throw std::invalid_argument("at least one active Management or HR account must remain");
}

static auto record_employee_change(
    ile::Repository::Connection &conn,
    const ile::Employee         &actor,
    long long                    employee_id,
    std::string_view             employee_nik,
    std::string_view             employee_name,
    std::string_view             action,
    std::string_view             details
) -> void {
    using Params = std::tuple<
        std::string_view,
        std::string_view,
        long long,
        std::string_view,
        std::string_view,
        std::string_view,
        std::string_view
    >;
    using Row                             = std::tuple<>;
    cpx::sql::Statement<Params, Row> stmt = {
        R"sql(
            INSERT INTO employee_changes (
                actor_id, actor_name, employee_id, employee_nik, employee_name, action, details, created_at
            )
            SELECT
                (SELECT id FROM employees WHERE nik = ?),
                ?,
                ?,
                ?,
                ?,
                ?,
                ?,
                datetime('now', 'localtime')
        )sql",
        {actor.nik, actor.name, employee_id, employee_nik, employee_name, action, details},
    };
    auto rows = conn(stmt);
    (void)rows;
}

auto ile::Repository::get_employee_admin_data(const Employee &actor) -> boost::asio::awaitable<EmployeeAdminData> {
    require_employee_admin(actor);
    auto [conn, release] = co_await reader.acquire();
    cpx::defer _         = release;

    EmployeeAdminData data;
    using EmptyParams                                         = std::tuple<>;
    using BranchRow                                           = std::tuple<long long, std::string_view>;
    cpx::sql::Statement<EmptyParams, BranchRow> branches_stmt = {
        "SELECT id, name FROM branches ORDER BY name",
        {},
    };
    auto branch_rows = conn(branches_stmt);
    branch_rows.for_each([&](long long id, std::string_view name) { data.branches.push_back({id, std::string(name)}); });

    using EmployeeRow =
        std::tuple<long long, std::string_view, std::string_view, long long, long long, std::string_view, long long, long long>;
    cpx::sql::Statement<EmptyParams, EmployeeRow> employees_stmt = {
        R"sql(
            SELECT
                employee.id,
                employee.nik,
                employee.name,
                employee.role,
                COALESCE(employee.branch_id, 0),
                COALESCE(branch.name, ''),
                employee.salary,
                employee.is_active
            FROM employees AS employee
            LEFT JOIN branches AS branch ON branch.id = employee.branch_id
            ORDER BY employee.is_active DESC, employee.name, employee.id
        )sql",
        {},
    };
    auto employee_rows = conn(employees_stmt);
    employee_rows.for_each([&](long long        id,
                               std::string_view nik,
                               std::string_view name,
                               long long        role,
                               long long        branch_id,
                               std::string_view branch_name,
                               long long        salary,
                               long long        active) {
        data.employees.push_back({
            id,
            std::string(nik),
            std::string(name),
            static_cast<Role>(role),
            branch_id,
            std::string(branch_name),
            salary,
            active != 0,
        });
    });

    using ChangeRow =
        std::tuple<std::string_view, std::string_view, std::string_view, std::string_view, std::string_view, std::string_view>;
    cpx::sql::Statement<EmptyParams, ChangeRow> changes_stmt = {
        R"sql(
            SELECT action, actor_name, employee_name, employee_nik, details, created_at
            FROM employee_changes
            ORDER BY created_at DESC, id DESC
            LIMIT 10
        )sql",
        {},
    };
    auto change_rows = conn(changes_stmt);
    change_rows.for_each([&](std::string_view action,
                             std::string_view actor_name,
                             std::string_view employee_name,
                             std::string_view employee_nik,
                             std::string_view details,
                             std::string_view created_at) {
        data.recent_changes.push_back({
            std::string(action),
            std::string(actor_name),
            std::string(employee_name),
            std::string(employee_nik),
            std::string(details),
            std::string(created_at),
        });
    });
    co_return data;
}

auto ile::Repository::add_employee(
    const Employee  &actor,
    std::string_view nik,
    std::string_view name,
    std::string_view password,
    Role             role,
    long long        branch_id,
    long long        salary
) -> boost::asio::awaitable<void> {
    require_employee_admin(actor);
    validate_role_branch(role, branch_id);
    if (nik.empty() || nik.size() > 32 || name.empty() || name.size() > 160)
        throw std::invalid_argument("enter a valid employee ID and name");
    if (password.size() < 8 || password.size() > 256)
        throw std::invalid_argument("the initial password must be between 8 and 256 characters");
    if (salary < 0)
        throw std::invalid_argument("salary cannot be negative");

    auto [conn, release] = co_await writer.acquire();
    cpx::defer _         = release;
    conn.begin_transaction();
    try {
        using NikParams                                      = std::tuple<std::string_view>;
        using IdRow                                          = std::tuple<long long>;
        cpx::sql::Statement<NikParams, IdRow> duplicate_stmt = {
            "SELECT id FROM employees WHERE nik = ?",
            {nik},
        };
        auto duplicate_rows = conn(duplicate_stmt);
        if (!duplicate_rows.is_done())
            throw std::invalid_argument("an employee with this ID already exists");
        duplicate_rows.next();

        if (role == Role::BranchLeader)
            ensure_leader_slot(conn, branch_id, 0);

        using InsertParams =
            std::tuple<std::string_view, std::string_view, std::string_view, long long, long long, long long, long long>;
        cpx::sql::Statement<InsertParams, IdRow> insert_stmt = {
            R"sql(
                INSERT INTO employees (nik, name, password, face_embedding, role, branch_id, salary, is_active)
                VALUES (?, ?, ?, X'', ?, CASE WHEN ? = 0 THEN NULL ELSE ? END, ?, 1)
                RETURNING id
            )sql",
            {nik, name, password, static_cast<long long>(role), branch_id, branch_id, salary},
        };
        auto insert_rows = conn(insert_stmt);
        if (insert_rows.is_done())
            throw std::invalid_argument("could not create employee");
        long long employee_id = 0;
        std::tie(employee_id) = insert_rows.get();
        insert_rows.next();

        if (role == Role::BranchLeader) {
            using LeaderParams                                      = std::tuple<long long, long long>;
            using EmptyRow                                          = std::tuple<>;
            cpx::sql::Statement<LeaderParams, EmptyRow> leader_stmt = {
                "UPDATE branches SET leader_id = ? WHERE id = ?",
                {employee_id, branch_id},
            };
            auto leader_rows = conn(leader_stmt);
            (void)leader_rows;
        }

        const auto details = "Role: " + employee_role_name(role);
        record_employee_change(conn, actor, employee_id, nik, name, "Added", details);
        conn.commit();
    } catch (...) {
        conn.cancel();
        throw;
    }
}

auto ile::Repository::change_employee_role(const Employee &actor, long long employee_id, Role role, long long branch_id)
    -> boost::asio::awaitable<void> {
    require_employee_admin(actor);
    validate_role_branch(role, branch_id);
    if (employee_id <= 0 || employee_id == 0)
        throw std::invalid_argument("select an employee");

    auto [conn, release] = co_await writer.acquire();
    cpx::defer _         = release;
    conn.begin_transaction();
    try {
        using EmployeeParams = std::tuple<long long>;
        using EmployeeRow    = std::tuple<std::string_view, std::string_view, long long, long long, long long>;
        cpx::sql::Statement<EmployeeParams, EmployeeRow> employee_stmt = {
            "SELECT nik, name, role, COALESCE(branch_id, 0), is_active FROM employees WHERE id = ?",
            {employee_id},
        };
        auto employee_rows = conn(employee_stmt);
        if (employee_rows.is_done())
            throw std::invalid_argument("employee not found");

        std::string_view nik_view, name_view;
        long long        old_role_value = 0, old_branch_id = 0, active = 0;
        std::tie(nik_view, name_view, old_role_value, old_branch_id, active) = employee_rows.get();
        const std::string nik(nik_view), name(name_view);
        employee_rows.next();
        if (active == 0)
            throw std::invalid_argument("reactivate this employee before changing their role");
        if (nik == actor.nik)
            throw std::invalid_argument("you cannot change your own account role");

        const auto old_role  = static_cast<Role>(old_role_value);
        const bool old_admin = old_role == Role::Management || old_role == Role::HR;
        const bool new_admin = role == Role::Management || role == Role::HR;
        if (old_admin && !new_admin)
            ensure_another_employee_admin(conn, employee_id);

        if (role == Role::BranchLeader)
            ensure_leader_slot(conn, branch_id, employee_id);

        using LeaderParams                                            = std::tuple<long long>;
        using EmptyRow                                                = std::tuple<>;
        cpx::sql::Statement<LeaderParams, EmptyRow> clear_leader_stmt = {
            "UPDATE branches SET leader_id = NULL WHERE leader_id = ?",
            {employee_id},
        };
        auto clear_rows = conn(clear_leader_stmt);
        (void)clear_rows;

        using UpdateParams                                       = std::tuple<long long, long long, long long, long long>;
        using UpdateRow                                          = std::tuple<long long>;
        cpx::sql::Statement<UpdateParams, UpdateRow> update_stmt = {
            R"sql(
                UPDATE employees
                SET role = ?, branch_id = CASE WHEN ? = 0 THEN NULL ELSE ? END
                WHERE id = ? AND is_active = 1
                RETURNING id
            )sql",
            {static_cast<long long>(role), branch_id, branch_id, employee_id},
        };
        auto update_rows = conn(update_stmt);
        if (update_rows.is_done())
            throw std::invalid_argument("employee role was not changed");
        update_rows.next();

        if (role == Role::BranchLeader) {
            using SetLeaderParams                                          = std::tuple<long long, long long>;
            cpx::sql::Statement<SetLeaderParams, EmptyRow> set_leader_stmt = {
                "UPDATE branches SET leader_id = ? WHERE id = ?",
                {employee_id, branch_id},
            };
            auto set_leader_rows = conn(set_leader_stmt);
            (void)set_leader_rows;
        }

        std::string details = employee_role_name(old_role) + " → " + employee_role_name(role);
        if (old_branch_id != branch_id)
            details += branch_id == 0 ? " · Head office" : " · Branch " + std::to_string(branch_id);
        record_employee_change(conn, actor, employee_id, nik, name, "Role changed", details);
        conn.commit();
    } catch (...) {
        conn.cancel();
        throw;
    }
}

auto ile::Repository::remove_employee(const Employee &actor, long long employee_id) -> boost::asio::awaitable<void> {
    require_employee_admin(actor);
    if (employee_id <= 0)
        throw std::invalid_argument("select an employee");

    auto [conn, release] = co_await writer.acquire();
    cpx::defer _         = release;
    conn.begin_transaction();
    try {
        using EmployeeParams = std::tuple<long long>;
        using EmployeeRow    = std::tuple<std::string_view, std::string_view, long long, long long, long long>;
        cpx::sql::Statement<EmployeeParams, EmployeeRow> employee_stmt = {
            "SELECT nik, name, role, is_active, id FROM employees WHERE id = ?",
            {employee_id},
        };
        auto employee_rows = conn(employee_stmt);
        if (employee_rows.is_done())
            throw std::invalid_argument("employee not found");

        std::string_view nik_view, name_view;
        long long        role_value = 0, active = 0, selected_id = 0;
        std::tie(nik_view, name_view, role_value, active, selected_id) = employee_rows.get();
        const std::string nik(nik_view), name(name_view);
        employee_rows.next();
        if (active == 0)
            throw std::invalid_argument("employee is already inactive");
        if (nik == actor.nik)
            throw std::invalid_argument("you cannot remove your own account");
        const auto target_role = static_cast<Role>(role_value);
        if (target_role == Role::Management || target_role == Role::HR)
            ensure_another_employee_admin(conn, selected_id);

        using TargetParams                                           = std::tuple<long long>;
        using UpdateRow                                              = std::tuple<long long>;
        cpx::sql::Statement<TargetParams, UpdateRow> deactivate_stmt = {
            "UPDATE employees SET is_active = 0 WHERE id = ? RETURNING id",
            {selected_id},
        };
        auto deactivate_rows = conn(deactivate_stmt);
        if (deactivate_rows.is_done())
            throw std::invalid_argument("employee could not be removed");
        deactivate_rows.next();

        using EmptyRow                                            = std::tuple<>;
        cpx::sql::Statement<TargetParams, EmptyRow> sessions_stmt = {
            "DELETE FROM sessions WHERE employee_id = ?",
            {selected_id},
        };
        auto session_rows = conn(sessions_stmt);
        (void)session_rows;

        cpx::sql::Statement<TargetParams, EmptyRow> leader_stmt = {
            "UPDATE branches SET leader_id = NULL WHERE leader_id = ?",
            {selected_id},
        };
        auto leader_rows = conn(leader_stmt);
        (void)leader_rows;

        record_employee_change(conn, actor, selected_id, nik, name, "Removed", "Account deactivated");
        conn.commit();
    } catch (...) {
        conn.cancel();
        throw;
    }
}

auto ile::Repository::restore_employee(const Employee &actor, long long employee_id) -> boost::asio::awaitable<void> {
    require_employee_admin(actor);
    if (employee_id <= 0)
        throw std::invalid_argument("select an employee");

    auto [conn, release] = co_await writer.acquire();
    cpx::defer _         = release;
    conn.begin_transaction();
    try {
        using EmployeeParams = std::tuple<long long>;
        using EmployeeRow    = std::tuple<std::string_view, std::string_view, long long, long long, long long>;
        cpx::sql::Statement<EmployeeParams, EmployeeRow> employee_stmt = {
            "SELECT nik, name, role, COALESCE(branch_id, 0), is_active FROM employees WHERE id = ?",
            {employee_id},
        };
        auto employee_rows = conn(employee_stmt);
        if (employee_rows.is_done())
            throw std::invalid_argument("employee not found");

        std::string_view nik_view, name_view;
        long long        role_value = 0, branch_id = 0, active = 0;
        std::tie(nik_view, name_view, role_value, branch_id, active) = employee_rows.get();
        const std::string nik(nik_view), name(name_view);
        employee_rows.next();
        if (active != 0)
            throw std::invalid_argument("employee is already active");

        const auto role = static_cast<Role>(role_value);
        if (role == Role::BranchLeader)
            ensure_leader_slot(conn, branch_id, employee_id);

        using UpdateRow                                             = std::tuple<long long>;
        cpx::sql::Statement<EmployeeParams, UpdateRow> restore_stmt = {
            "UPDATE employees SET is_active = 1 WHERE id = ? RETURNING id",
            {employee_id},
        };
        auto restore_rows = conn(restore_stmt);
        if (restore_rows.is_done())
            throw std::invalid_argument("employee could not be reactivated");
        restore_rows.next();

        if (role == Role::BranchLeader) {
            using SetLeaderParams                                          = std::tuple<long long, long long>;
            using EmptyRow                                                 = std::tuple<>;
            cpx::sql::Statement<SetLeaderParams, EmptyRow> set_leader_stmt = {
                "UPDATE branches SET leader_id = ? WHERE id = ?",
                {employee_id, branch_id},
            };
            auto set_leader_rows = conn(set_leader_stmt);
            (void)set_leader_rows;
        }

        record_employee_change(conn, actor, employee_id, nik, name, "Reactivated", "");
        conn.commit();
    } catch (...) {
        conn.cancel();
        throw;
    }
}
