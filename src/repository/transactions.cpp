module;

#include <boost/asio.hpp>
#include <cmath>

module ile;
import cpx;

// just so that clangd not complaining on mac
static boost::asio::awaitable<void> foo [[maybe_unused]] (ile::ConnectionPool &pool) {
    auto [conn, release] = co_await pool.acquire();
    cpx::defer _         = release;
}

static auto require_transaction_operator(const ile::Employee &employee) -> void {
    if ((employee.role != ile::Role::BranchStaff && employee.role != ile::Role::BranchLeader) || employee.branch_id <= 0)
        throw std::invalid_argument("transactions can only be managed by branch staff or branch leaders");
}

static auto require_transaction_reader(const ile::Employee &employee) -> void {
    if (employee.role != ile::Role::BranchStaff && employee.role != ile::Role::BranchLeader &&
        employee.role != ile::Role::Management && employee.role != ile::Role::HR)
        throw std::invalid_argument("transaction access is not available for this role");
}

static auto require_presentation_operator(const ile::Employee &employee) -> void {
    if (employee.role != ile::Role::BranchStaff && employee.role != ile::Role::BranchLeader)
        throw std::invalid_argument("presentation is only available to branch staff and branch leaders");
}

static auto refresh_transaction_total(ile::Repository::Connection &conn, long long transaction_id) -> void {
    using Params                          = std::tuple<long long, long long, long long, long long>;
    using Row                             = std::tuple<>;
    cpx::sql::Statement<Params, Row> stmt = {
        R"sql(
            UPDATE transactions
            SET subtotal = COALESCE(
                    (SELECT SUM(subtotal) FROM transaction_items WHERE transaction_id = ?), 0
                ),
                total = MAX(
                    0,
                    COALESCE((SELECT SUM(subtotal) FROM transaction_items WHERE transaction_id = ?), 0) - discount
                ),
                status = CASE WHEN EXISTS (
                    SELECT 1 FROM transaction_items WHERE transaction_id = ?
                ) THEN 1 ELSE 0 END,
                current_step = 2
            WHERE id = ?
        )sql",
        {transaction_id, transaction_id, transaction_id, transaction_id},
    };
    auto rows = conn(stmt);
    (void)rows;
}

static auto
touch_transaction(ile::Repository::Connection &conn, long long transaction_id, std::string_view employee_nik) -> void {
    using Params                          = std::tuple<std::string_view, long long>;
    using Row                             = std::tuple<>;
    cpx::sql::Statement<Params, Row> stmt = {
        R"sql(
            UPDATE transactions
            SET updated_at = datetime('now', 'localtime'),
                updated_by = (SELECT id FROM employees WHERE nik = ?)
            WHERE id = ?
        )sql",
        {employee_nik, transaction_id},
    };
    auto rows = conn(stmt);
    (void)rows;
}

auto ile::Repository::get_catalog_items() -> boost::asio::awaitable<std::vector<CatalogItem>> {
    auto [conn, release]       = co_await reader.acquire();
    cpx::defer               _ = release;
    std::vector<CatalogItem> items;

    using Params                          = std::tuple<>;
    using Row                             = std::tuple<long long, std::string_view, std::string_view, double>;
    cpx::sql::Statement<Params, Row> stmt = {
        R"sql(
            SELECT id, name, variant, purity
            FROM items
            ORDER BY type, category, name, variant
        )sql",
        {},
    };

    auto rows = conn(stmt);
    rows.for_each([&](long long id, std::string_view name, std::string_view variant, double purity) {
        items.push_back({id, std::string(name), std::string(variant), purity});
    });
    co_return items;
}

static auto select_transactions(
    ile::Repository               &repo,
    const ile::Employee           &employee,
    const ile::TransactionFilters &filters,
    bool                           presentation_only,
    bool                           today_only
) -> boost::asio::awaitable<std::vector<ile::TransactionListItem>> {
    require_transaction_reader(employee);
    if (filters.branch_id > 0 && employee.role != ile::Role::Management && employee.role != ile::Role::HR &&
        filters.branch_id != employee.branch_id)
        throw std::invalid_argument("transaction filter is outside the employee's branch");
    if (filters.type < -1 || filters.type > 1)
        throw std::invalid_argument("select a valid transaction type");
    if (filters.appraiser.size() > 120 || filters.customer_name.size() > 160 || filters.item_name.size() > 160)
        throw std::invalid_argument("transaction filter is too long");

    auto [conn, release] = co_await repo.reader.acquire();
    cpx::defer _         = release;

    using Params = std::tuple<
        long long,
        std::string_view,
        long long,
        long long,
        long long,
        long long,
        long long,
        std::string_view,
        std::string_view,
        std::string_view,
        std::string_view,
        long long,
        long long,
        std::string_view,
        std::string_view,
        std::string_view,
        std::string_view,
        std::string_view,
        std::string_view,
        std::string_view,
        std::string_view,
        long long,
        long long
    >;
    using Row = std::tuple<
        long long,
        std::string_view,
        std::string_view,
        std::string_view,
        std::string_view,
        std::string_view,
        std::string_view,
        long long,
        long long,
        long long,
        long long,
        long long,
        long long,
        long long,
        long long
    >;
    cpx::sql::Statement<Params, Row> stmt = {
        R"sql(
            SELECT
                t.id,
                t.transaction_number,
                t.customer_name,
                CASE
                    WHEN t.customer_identifier != '' THEN t.customer_identifier
                    WHEN t.customer_id != 0 THEN CAST(t.customer_id AS TEXT)
                    ELSE ''
                END,
                t.transaction_date,
                b.name,
                e.name,
                t.type,
                CASE
                    WHEN t.payment_status = 2 OR (t.total > 0 AND t.paid_amount >= t.total) THEN 2
                    ELSE t.status
                END,
                t.total,
                COUNT(DISTINCT ti.id),
                t.current_step,
                CASE
                    WHEN COUNT(DISTINCT ti.id) > 0
                      AND t.status != 3
                      AND t.payment_status != 2
                      AND (t.total = 0 OR t.paid_amount < t.total)
                     AND date(t.transaction_date) < date('now', 'localtime')
                    THEN 1 ELSE 0
                END,
                CASE WHEN date(t.transaction_date) = date('now', 'localtime') THEN 1 ELSE 0 END,
                CASE
                    WHEN date(t.transaction_date) = date('now', 'localtime')
                     AND t.status IN (0, 1)
                     AND t.payment_status = 0
                     AND t.paid_amount = 0
                    THEN 1 ELSE 0
                END
            FROM transactions AS t
            JOIN branches AS b ON b.id = t.branch_id
            JOIN employees AS e ON e.id = t.employee_id
            LEFT JOIN transaction_items AS ti ON ti.transaction_id = t.id
            WHERE (
                    (? = 0 AND t.employee_id = (SELECT id FROM employees WHERE nik = ?))
                 OR (? = 1 AND t.branch_id = ?)
                 OR (? IN (2, 3))
              )
              AND (? = 0 OR t.status != 3)
              AND (? = 0 OR date(t.transaction_date) = date('now', 'localtime'))
              AND (? = '' OR date(t.transaction_date) >= date(?))
              AND (? = '' OR date(t.transaction_date) <= date(?))
              AND (? = 0 OR t.branch_id = ?)
              AND (
                    ? = ''
                 OR lower(e.name) LIKE '%' || lower(?) || '%'
                 OR lower(e.nik) LIKE '%' || lower(?) || '%'
              )
              AND (? = '' OR lower(t.customer_name) LIKE '%' || lower(?) || '%')
              AND (
                    ? = ''
                 OR EXISTS (
                     SELECT 1
                     FROM transaction_items AS filter_item
                     WHERE filter_item.transaction_id = t.id
                       AND (
                            lower(filter_item.name) LIKE '%' || lower(?) || '%'
                         OR lower(filter_item.variant) LIKE '%' || lower(?) || '%'
                       )
                 )
              )
              AND (? = -1 OR t.type = ?)
            GROUP BY t.id
            ORDER BY t.transaction_date DESC, t.id DESC
        )sql",
        {
          static_cast<long long>(employee.role),
          employee.nik,
          static_cast<long long>(employee.role),
          employee.branch_id,
          static_cast<long long>(employee.role),
          presentation_only ? 1LL : 0LL,
          today_only ? 1LL : 0LL,
          filters.date_from,
          filters.date_from,
          filters.date_to,
          filters.date_to,
          filters.branch_id,
          filters.branch_id,
          filters.appraiser,
          filters.appraiser,
          filters.appraiser,
          filters.customer_name,
          filters.customer_name,
          filters.item_name,
          filters.item_name,
          filters.item_name,
          filters.type,
          filters.type,
          },
    };

    std::vector<ile::TransactionListItem> transactions;
    auto                                  rows = conn(stmt);
    rows.for_each([&](long long        id,
                      std::string_view number,
                      std::string_view customer,
                      std::string_view customer_identifier,
                      std::string_view date,
                      std::string_view branch_name,
                      std::string_view appraiser_name,
                      long long        type,
                      long long        status,
                      long long        total,
                      long long        item_count,
                      long long        step,
                       long long        expired,
                       long long        is_today,
                       long long        can_edit) {
        transactions.push_back({
            id,
            std::string(number),
            std::string(customer),
            std::string(customer_identifier),
            std::string(date),
            std::string(branch_name),
            std::string(appraiser_name),
            static_cast<ile::TransactionType>(type),
            static_cast<ile::TransactionStatus>(status),
            total,
            item_count,
            step,
             expired != 0,
             is_today != 0,
             can_edit != 0,
         });
    });
    co_return transactions;
}

auto ile::Repository::get_transactions(const Employee &employee) -> boost::asio::awaitable<std::vector<TransactionListItem>> {
    co_return co_await select_transactions(*this, employee, TransactionFilters{}, false, true);
}

auto ile::Repository::get_transactions(const Employee &employee, const TransactionFilters &filters)
    -> boost::asio::awaitable<std::vector<TransactionListItem>> {
    const bool today_only = filters.date_from.empty() && filters.date_to.empty();
    co_return co_await select_transactions(*this, employee, filters, false, today_only);
}

auto ile::Repository::get_presentable_transactions(const Employee &employee)
    -> boost::asio::awaitable<std::vector<TransactionListItem>> {
    require_presentation_operator(employee);
    co_return co_await select_transactions(*this, employee, TransactionFilters{}, true, false);
}

auto ile::Repository::get_transaction(const Employee &employee, long long transaction_id)
    -> boost::asio::awaitable<TransactionRecord> {
    require_transaction_reader(employee);
    auto [conn, release] = co_await reader.acquire();
    cpx::defer _         = release;

    using Params = std::tuple<long long, long long, long long, long long>;
    using Row    = std::tuple<
        long long,
        long long,
        std::string_view,
        std::string_view,
        std::string_view,
        std::string_view,
        std::string_view,
        std::string_view,
        long long,
        long long,
        long long,
        long long,
        long long,
        long long,
        long long,
        long long,
        std::string_view,
        long long
    >;
    cpx::sql::Statement<Params, Row> transaction_stmt = {
        R"sql(
            SELECT
                t.id,
                t.customer_id,
                CASE
                    WHEN t.customer_identifier != '' THEN t.customer_identifier
                    WHEN t.customer_id != 0 THEN CAST(t.customer_id AS TEXT)
                    ELSE ''
                END,
                t.customer_source,
                t.customer_name,
                t.transaction_number,
                t.transaction_date,
                b.name,
                t.type,
                CASE
                    WHEN t.payment_status = 2 OR (t.total > 0 AND t.paid_amount >= t.total) THEN 2
                    ELSE t.status
                END,
                t.subtotal,
                t.discount,
                t.total,
                t.paid_amount,
                t.payment_status,
                t.current_step,
                t.notes,
                CASE WHEN date(t.transaction_date) = date('now', 'localtime') THEN 1 ELSE 0 END
            FROM transactions AS t
            JOIN branches AS b ON b.id = t.branch_id
            WHERE t.id = ?
              AND ((? IN (2, 3)) OR (? IN (0, 1) AND t.branch_id = ?))
        )sql",
        {
          transaction_id, static_cast<long long>(employee.role),
          static_cast<long long>(employee.role),
          employee.branch_id,
          },
    };

    auto transaction_rows = conn(transaction_stmt);
    if (transaction_rows.is_done())
        throw std::invalid_argument("transaction not found");

    TransactionRecord transaction;
    long long         type, status, payment_status;
    long long         is_today = 0;
    std::string_view  customer_identifier, customer_source, customer_name, number, date, branch_name, notes;
    std::tie(
        transaction.id,
        transaction.customer_id,
        customer_identifier,
        customer_source,
        customer_name,
        number,
        date,
        branch_name,
        type,
        status,
        transaction.subtotal,
        transaction.discount,
        transaction.total,
        transaction.paid_amount,
        payment_status,
        transaction.current_step,
        notes,
        is_today
    )                               = transaction_rows.get();
    transaction.customer_identifier = customer_identifier;
    transaction.customer_source     = customer_source;
    transaction.customer_name       = customer_name;
    transaction.transaction_number  = number;
    transaction.transaction_date    = date;
    transaction.branch_name         = branch_name;
    transaction.type                = static_cast<TransactionType>(type);
    transaction.status              = static_cast<TransactionStatus>(status);
    transaction.payment_status      = static_cast<PaymentStatus>(payment_status);
    transaction.notes               = notes;
    transaction.is_today            = is_today != 0;
    transaction_rows.next();

    using TransactionId = std::tuple<long long>;
    using ItemRow       = std::tuple<
        long long,
        long long,
        std::string_view,
        std::string_view,
        long long,
        double,
        long long,
        long long,
        long long,
        std::string_view,
        std::string_view,
        std::string_view,
        std::string_view
    >;
    cpx::sql::Statement<TransactionId, ItemRow> items_stmt = {
        R"sql(
            SELECT
                id, item_id, name, variant, weight_mg, purity, condition, adjustment, subtotal,
                appraisal_notes, jewelry_photo, scale_photo, xrf_photo
            FROM transaction_items
            WHERE transaction_id = ?
            ORDER BY id
        )sql",
        {transaction.id},
    };
    auto item_rows = conn(items_stmt);
    item_rows.for_each([&](long long        id,
                           long long        item_id,
                           std::string_view name,
                           std::string_view variant,
                           long long        weight_mg,
                           double           purity,
                           long long        condition,
                           long long        adjustment,
                           long long        subtotal,
                           std::string_view notes,
                           std::string_view jewelry_photo,
                           std::string_view scale_photo,
                           std::string_view xrf_photo) {
        transaction.items.push_back({
            id,
            item_id,
            std::string(name),
            std::string(variant),
            weight_mg,
            purity,
            static_cast<ItemCondition>(condition),
            adjustment,
            subtotal,
            std::string(notes),
            std::string(jewelry_photo),
            std::string(scale_photo),
            std::string(xrf_photo),
        });
    });

    co_return transaction;
}

auto ile::Repository::create_transaction_draft(
    const Employee  &employee,
    std::string_view customer_identifier,
    std::string_view customer_name,
    std::string_view customer_source,
    TransactionType  type
) -> boost::asio::awaitable<long long> {
    require_transaction_operator(employee);
    if (customer_name.empty() || customer_name.size() > 160 || customer_identifier.size() > 100)
        throw std::invalid_argument("enter a valid customer name and identifier");
    if (customer_source != "instagram" && customer_source != "radio")
        throw std::invalid_argument("choose how the customer heard about us");

    auto [conn, release] = co_await writer.acquire();
    cpx::defer _         = release;
    conn.begin_transaction();
    try {
        using Params = std::tuple<
            long long,
            std::string_view,
            long long,
            std::string_view,
            std::string_view,
            std::string_view,
            long long,
            std::string_view
        >;
        using Row                                    = std::tuple<long long>;
        cpx::sql::Statement<Params, Row> insert_stmt = {
            R"sql(
                INSERT INTO transactions (
                    branch_id, employee_id, customer_id, customer_identifier, customer_source, customer_name, type, status,
                    current_step, transaction_number, transaction_date, updated_at, updated_by,
                    notes, subtotal, discount, total, paid_amount, payment_status
                )
                VALUES (
                    ?,
                    (SELECT id FROM employees WHERE nik = ? AND branch_id = ?),
                    0, ?, ?, ?, ?, 0, 2,
                    'ILE-' || strftime('%Y%m%d%H%M%S', 'now', 'localtime') || '-' || lower(hex(randomblob(6))),
                    datetime('now', 'localtime'),
                    datetime('now', 'localtime'),
                    (SELECT id FROM employees WHERE nik = ?),
                    '',
                    0, 0, 0, 0, 0
                )
                RETURNING id
            )sql",
            {employee.branch_id,
              employee.nik,
              employee.branch_id,
              customer_identifier, customer_source,
              customer_name, static_cast<long long>(type),
              employee.nik},
        };
        auto insert_rows = conn(insert_stmt);
        if (insert_rows.is_done())
            throw std::invalid_argument("could not create transaction for this employee");
        const auto [transaction_id] = insert_rows.get();
        insert_rows.next();

        conn.commit();
        co_return transaction_id;
    } catch (...) {
        conn.cancel();
        throw;
    }
}

auto ile::Repository::update_transaction_customer(
    const Employee  &employee,
    long long        transaction_id,
    std::string_view customer_identifier,
    std::string_view customer_name,
    std::string_view customer_source,
    TransactionType  type
) -> boost::asio::awaitable<void> {
    require_transaction_operator(employee);
    if (customer_name.empty() || customer_name.size() > 160 || customer_identifier.size() > 100)
        throw std::invalid_argument("enter a valid customer name and identifier");
    if (customer_source != "instagram" && customer_source != "radio")
        throw std::invalid_argument("choose how the customer heard about us");

    auto [conn, release] = co_await writer.acquire();
    cpx::defer _         = release;
    using Params         = std::tuple<std::string_view, std::string_view, std::string_view, long long, long long, long long>;
    using Row            = std::tuple<long long>;
    cpx::sql::Statement<Params, Row> stmt = {
        R"sql(
            UPDATE transactions
            SET customer_identifier = ?, customer_source = ?, customer_name = ?, type = ?
            WHERE id = ? AND branch_id = ? AND status IN (0, 1)
              AND payment_status = 0 AND paid_amount = 0
              AND date(transaction_date) = date('now', 'localtime')
            RETURNING id
        )sql",
        {customer_identifier, customer_source, customer_name, static_cast<long long>(type), transaction_id, employee.branch_id},
    };
    auto rows = conn(stmt);
    if (rows.is_done())
        throw std::invalid_argument("editable transaction not found");
    rows.next();
    touch_transaction(conn, transaction_id, employee.nik);
    co_return;
}

struct TodayItemPrice {
    long long       item_id    = 0;
    std::string     name;
    std::string     variant;
    ile::ItemType   type       = ile::ItemType::Gold;
    ile::WeightUnit unit       = ile::WeightUnit::Gram;
    long long       price_id   = 0;
    long long       unit_price = 0;
};

static auto get_today_latest_price_list_id(ile::Repository::Connection &conn, long long branch_id) -> long long {
    using Params                          = std::tuple<long long>;
    using Row                             = std::tuple<long long>;
    cpx::sql::Statement<Params, Row> stmt = {
        R"sql(
            SELECT id
            FROM price_lists
            WHERE branch_id = ?
              AND effective_date = date('now', 'localtime')
            ORDER BY created_at DESC, id DESC
            LIMIT 1
        )sql",
        {branch_id},
    };
    auto rows = conn(stmt);
    if (rows.is_done())
        throw std::invalid_argument("today's price list has not been set for this branch");
    const auto [price_list_id] = rows.get();
    rows.next();
    return price_list_id;
}

static auto get_today_item_price(ile::Repository::Connection &conn, long long branch_id, long long item_id) -> TodayItemPrice {
    const auto price_list_id = get_today_latest_price_list_id(conn, branch_id);
    using Params             = std::tuple<long long, long long>;
    using Row = std::tuple<long long, std::string_view, std::string_view, long long, long long, long long, long long>;
    cpx::sql::Statement<Params, Row> stmt = {
        R"sql(
            SELECT i.id, i.name, i.variant, i.type, i.unit, p.id, p.price
            FROM prices AS p
            JOIN items AS i ON i.id = p.item_id
            WHERE p.price_list_id = ?
              AND i.id = ?
        )sql",
        {price_list_id, item_id},
    };
    auto rows = conn(stmt);
    if (rows.is_done())
        throw std::invalid_argument("today's price is not set for the selected item");
    TodayItemPrice   result;
    std::string_view name, variant;
    long long        type = 0, unit = 0;
    std::tie(result.item_id, name, variant, type, unit, result.price_id, result.unit_price) = rows.get();
    result.name    = std::string(name);
    result.variant = std::string(variant);
    result.type    = static_cast<ile::ItemType>(type);
    result.unit    = static_cast<ile::WeightUnit>(unit);
    rows.next();
    if (result.unit_price <= 0)
        throw std::invalid_argument("today's price is not set for the selected item");
    return result;
}

static auto get_today_default_item_price(ile::Repository::Connection &conn, long long branch_id) -> TodayItemPrice {
    const auto price_list_id = get_today_latest_price_list_id(conn, branch_id);
    using Params             = std::tuple<long long>;
    using Row = std::tuple<long long, std::string_view, std::string_view, long long, long long, long long, long long>;
    cpx::sql::Statement<Params, Row> stmt = {
        R"sql(
            SELECT i.id, i.name, i.variant, i.type, i.unit, p.id, p.price
            FROM prices AS p
            JOIN items AS i ON i.id = p.item_id
            WHERE p.price_list_id = ?
              AND p.price > 0
            ORDER BY i.type, i.category, i.name, i.variant
            LIMIT 1
        )sql",
        {price_list_id},
    };
    auto rows = conn(stmt);
    if (rows.is_done())
        throw std::invalid_argument("today's price list has no item prices set for this branch");
    TodayItemPrice   result;
    std::string_view name, variant;
    long long        type = 0, unit = 0;
    std::tie(result.item_id, name, variant, type, unit, result.price_id, result.unit_price) = rows.get();
    result.name    = std::string(name);
    result.variant = std::string(variant);
    result.type    = static_cast<ile::ItemType>(type);
    result.unit    = static_cast<ile::WeightUnit>(unit);
    rows.next();
    return result;
}

static auto calculate_item_subtotal(
    ile::ItemType type, ile::WeightUnit unit, long long unit_price, long long weight_mg, double purity
) -> long long {
    if (unit_price <= 0 || weight_mg <= 0)
        return 0;
    const double weight_in_unit =
        unit == ile::WeightUnit::Kilogram ? static_cast<double>(weight_mg) / 1000000.0
                                          : static_cast<double>(weight_mg) / 1000.0;
    const double factor = type == ile::ItemType::Gold ? weight_in_unit : (weight_in_unit * purity);
    if (factor <= 0.0)
        return 0;
    return static_cast<long long>(std::llround(static_cast<double>(unit_price) * factor));
}

auto ile::Repository::add_transaction_item(const Employee &employee, long long transaction_id)
    -> boost::asio::awaitable<long long> {
    require_transaction_operator(employee);
    auto [conn, release] = co_await writer.acquire();
    cpx::defer _         = release;
    conn.begin_transaction();
    try {
        const auto default_item = get_today_default_item_price(conn, employee.branch_id);
        using Params =
            std::tuple<long long, long long, long long, std::string_view, std::string_view, long long, long long>;
        using Row                                    = std::tuple<long long>;
        cpx::sql::Statement<Params, Row> insert_stmt = {
            R"sql(
                INSERT INTO transaction_items (
                    transaction_id, item_id, price_id, name, variant, weight_mg, purity,
                    condition, adjustment, subtotal, appraisal_notes
                )
                SELECT ?, ?, ?, ?, ?, 0, 0.0, 0, 0, 0, ''
                WHERE EXISTS (
                    SELECT 1 FROM transactions AS t
                     WHERE t.id = ? AND t.branch_id = ? AND t.status IN (0, 1)
                       AND t.payment_status = 0 AND t.paid_amount = 0
                       AND date(t.transaction_date) = date('now', 'localtime')
                )
                RETURNING id
            )sql",
            {
                transaction_id,
                default_item.item_id,
                default_item.price_id,
                default_item.name,
                default_item.variant,
                transaction_id,
                employee.branch_id,
            },
        };
        auto rows = conn(insert_stmt);
        if (rows.is_done())
            throw std::invalid_argument("editable transaction not found");
        const auto [item_row_id] = rows.get();
        rows.next();
        refresh_transaction_total(conn, transaction_id);
        touch_transaction(conn, transaction_id, employee.nik);
        conn.commit();
        co_return item_row_id;
    } catch (...) {
        conn.cancel();
        throw;
    }
}

auto ile::Repository::add_transaction_item(
    const Employee  &employee,
    long long        transaction_id,
    long long        item_id,
    long long        weight_mg,
    double           purity,
    ItemCondition    condition,
    long long        adjustment,
    std::string_view appraisal_notes
) -> boost::asio::awaitable<long long> {
    require_transaction_operator(employee);
    if (weight_mg < 0 || adjustment < 0 || purity < 0 || purity > 1 || appraisal_notes.size() > 1000 ||
        static_cast<long long>(condition) < 0 || static_cast<long long>(condition) > 4)
        throw std::invalid_argument("enter valid measurement results and value");

    auto [conn, release] = co_await writer.acquire();
    cpx::defer _         = release;
    conn.begin_transaction();
    try {
        const auto priced   = get_today_item_price(conn, employee.branch_id, item_id);
        const auto subtotal = calculate_item_subtotal(priced.type, priced.unit, priced.unit_price, weight_mg, purity);
        using Params = std::tuple<
            long long,
            long long,
            long long,
            std::string_view,
            std::string_view,
            long long,
            double,
            long long,
            long long,
            long long,
            std::string_view,
            long long,
            long long
        >;
        using Row                                    = std::tuple<long long>;
        cpx::sql::Statement<Params, Row> insert_stmt = {
            R"sql(
                INSERT INTO transaction_items (
                    transaction_id, item_id, price_id, name, variant, weight_mg, purity,
                    condition, adjustment, subtotal, appraisal_notes
                )
                SELECT ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?
                WHERE EXISTS (
                    SELECT 1 FROM transactions AS t
                     WHERE t.id = ? AND t.branch_id = ? AND t.status IN (0, 1)
                       AND t.payment_status = 0 AND t.paid_amount = 0
                       AND date(t.transaction_date) = date('now', 'localtime')
                )
                RETURNING id
            )sql",
            {
                transaction_id,
                priced.item_id,
                priced.price_id,
                priced.name,
                priced.variant,
                weight_mg,
                purity,
                static_cast<long long>(condition),
                adjustment,
                subtotal,
                appraisal_notes,
                transaction_id,
                employee.branch_id,
            },
        };
        auto rows = conn(insert_stmt);
        if (rows.is_done())
            throw std::invalid_argument("editable transaction or catalog item not found");
        const auto [item_row_id] = rows.get();
        rows.next();
        refresh_transaction_total(conn, transaction_id);
        touch_transaction(conn, transaction_id, employee.nik);
        conn.commit();
        co_return item_row_id;
    } catch (...) {
        conn.cancel();
        throw;
    }
}

auto ile::Repository::update_transaction_item(
    const Employee  &employee,
    long long        transaction_id,
    long long        transaction_item_id,
    long long        item_id,
    long long        weight_mg,
    double           purity,
    ItemCondition    condition,
    long long        adjustment,
    std::string_view appraisal_notes
) -> boost::asio::awaitable<void> {
    require_transaction_operator(employee);
    if (weight_mg < 0 || adjustment < 0 || purity < 0 || purity > 1 || appraisal_notes.size() > 1000 ||
        static_cast<long long>(condition) < 0 || static_cast<long long>(condition) > 4)
        throw std::invalid_argument("enter valid measurement results and value");

    auto [conn, release] = co_await writer.acquire();
    cpx::defer _         = release;
    conn.begin_transaction();
    try {
        const auto priced   = get_today_item_price(conn, employee.branch_id, item_id);
        const auto subtotal = calculate_item_subtotal(priced.type, priced.unit, priced.unit_price, weight_mg, purity);
        using Params = std::tuple<
            long long,
            long long,
            std::string_view,
            std::string_view,
            long long,
            double,
            long long,
            long long,
            long long,
            std::string_view,
            long long,
            long long,
            long long,
            long long
        >;
        using Row                             = std::tuple<long long>;
        cpx::sql::Statement<Params, Row> stmt = {
            R"sql(
                UPDATE transaction_items
                SET item_id = ?,
                    price_id = ?,
                    name = ?,
                    variant = ?,
                    weight_mg = ?,
                    purity = ?,
                    condition = ?,
                    adjustment = ?,
                    subtotal = ?,
                    appraisal_notes = ?
                WHERE id = ? AND transaction_id = ?
                  AND EXISTS (
                       SELECT 1 FROM transactions AS t
                        WHERE t.id = ? AND t.branch_id = ? AND t.status IN (0, 1)
                          AND t.payment_status = 0 AND t.paid_amount = 0
                          AND date(t.transaction_date) = date('now', 'localtime')
                   )
                RETURNING id
            )sql",
            {
                priced.item_id,
                priced.price_id,
                priced.name,
                priced.variant,
                weight_mg,
                purity,
                static_cast<long long>(condition),
                adjustment,
                subtotal,
                appraisal_notes,
                transaction_item_id,
                transaction_id,
                transaction_id,
                employee.branch_id,
            },
        };
        auto rows = conn(stmt);
        if (rows.is_done())
            throw std::invalid_argument("measurement item not found in an editable transaction");
        rows.next();
        refresh_transaction_total(conn, transaction_id);
        touch_transaction(conn, transaction_id, employee.nik);
        conn.commit();
        co_return;
    } catch (...) {
        conn.cancel();
        throw;
    }
}

auto ile::Repository::remove_transaction_item(const Employee &employee, long long transaction_id, long long item_id)
    -> boost::asio::awaitable<void> {
    require_transaction_operator(employee);
    auto [conn, release]                  = co_await writer.acquire();
    cpx::defer _                          = release;
    using Params                          = std::tuple<long long, long long, long long, long long>;
    using Row                             = std::tuple<long long>;
    cpx::sql::Statement<Params, Row> stmt = {
        R"sql(
            DELETE FROM transaction_items
            WHERE id = ? AND transaction_id = ?
              AND EXISTS (
                   SELECT 1 FROM transactions AS t
                    WHERE t.id = ? AND t.branch_id = ? AND t.status IN (0, 1)
                      AND t.payment_status = 0 AND t.paid_amount = 0
                      AND date(t.transaction_date) = date('now', 'localtime')
               )
            RETURNING id
        )sql",
        {item_id, transaction_id, transaction_id, employee.branch_id},
    };
    auto rows = conn(stmt);
    if (rows.is_done())
        throw std::invalid_argument("measurement item not found in an editable transaction");
    rows.next();
    refresh_transaction_total(conn, transaction_id);
    touch_transaction(conn, transaction_id, employee.nik);
    co_return;
}

auto ile::Repository::advance_transaction_to_review(const Employee &employee, long long transaction_id)
    -> boost::asio::awaitable<void> {
    require_transaction_operator(employee);
    auto [conn, release]                  = co_await writer.acquire();
    cpx::defer _                          = release;
    using Params                          = std::tuple<std::string_view, long long, long long, long long>;
    using Row                             = std::tuple<long long>;
    cpx::sql::Statement<Params, Row> stmt = {
        R"sql(
            UPDATE transactions
            SET current_step = 3,
                updated_at = datetime('now', 'localtime'),
                updated_by = (SELECT id FROM employees WHERE nik = ?)
            WHERE id = ? AND branch_id = ? AND status = 1 AND current_step = 2
              AND payment_status = 0 AND paid_amount = 0
              AND date(transaction_date) = date('now', 'localtime')
              AND EXISTS (SELECT 1 FROM transaction_items WHERE transaction_id = transactions.id)
            RETURNING id
        )sql",
        {employee.nik, transaction_id, employee.branch_id, transaction_id},
    };
    auto rows = conn(stmt);
    if (rows.is_done())
        throw std::invalid_argument("add at least one measurement before reviewing");
    co_return;
}

auto ile::Repository::return_transaction_to_measurements(const Employee &employee, long long transaction_id)
    -> boost::asio::awaitable<void> {
    require_transaction_operator(employee);
    auto [conn, release]                  = co_await writer.acquire();
    cpx::defer _                          = release;
    using Params                          = std::tuple<std::string_view, long long, long long>;
    using Row                             = std::tuple<long long>;
    cpx::sql::Statement<Params, Row> stmt = {
        R"sql(
            UPDATE transactions
            SET current_step = 2,
                updated_at = datetime('now', 'localtime'),
                updated_by = (SELECT id FROM employees WHERE nik = ?)
            WHERE id = ? AND branch_id = ? AND status = 1 AND current_step = 3
              AND payment_status = 0 AND paid_amount = 0
              AND date(transaction_date) = date('now', 'localtime')
            RETURNING id
        )sql",
        {employee.nik, transaction_id, employee.branch_id},
    };
    auto rows = conn(stmt);
    if (rows.is_done())
        throw std::invalid_argument("editable transaction review step not found");
    co_return;
}

auto ile::Repository::submit_transaction(const Employee &employee, long long transaction_id) -> boost::asio::awaitable<void> {
    require_transaction_operator(employee);
    auto [conn, release] = co_await writer.acquire();
    cpx::defer _         = release;
    conn.begin_transaction();
    try {
        using Params                                 = std::tuple<long long, long long, std::string_view, long long, long long>;
        using Row                                    = std::tuple<long long>;
        cpx::sql::Statement<Params, Row> submit_stmt = {
            R"sql(
                UPDATE transactions
                SET subtotal = (SELECT COALESCE(SUM(subtotal), 0) FROM transaction_items WHERE transaction_id = ?),
                    total = MAX(0, (SELECT COALESCE(SUM(subtotal), 0) FROM transaction_items WHERE transaction_id = ?) - discount),
                    current_step = 4,
                    updated_at = datetime('now', 'localtime'),
                    updated_by = (SELECT id FROM employees WHERE nik = ?)
                WHERE id = ? AND branch_id = ? AND status = 1 AND current_step = 3
                  AND payment_status = 0 AND paid_amount = 0
                  AND date(transaction_date) = date('now', 'localtime')
                  AND EXISTS (SELECT 1 FROM transaction_items WHERE transaction_id = transactions.id)
                RETURNING id
            )sql",
            {transaction_id, transaction_id, employee.nik, transaction_id, employee.branch_id},
        };
        auto rows = conn(submit_stmt);
        if (rows.is_done())
            throw std::invalid_argument("review the draft and add a measurement before submitting");
        rows.next();
        conn.commit();
    } catch (...) {
        conn.cancel();
        throw;
    }
    co_return;
}

auto ile::Repository::record_transaction_payment(
    const Employee &employee, long long transaction_id, PaymentMethod method, long long amount
) -> boost::asio::awaitable<void> {
    require_transaction_operator(employee);
    if (amount <= 0 || static_cast<long long>(method) < 0 || static_cast<long long>(method) > 2)
        throw std::invalid_argument("enter a valid payment amount and method");

    auto [conn, release] = co_await writer.acquire();
    cpx::defer _         = release;
    conn.begin_transaction();
    try {
        using TransactionParams                                                 = std::tuple<long long, long long>;
        using TransactionRow                                                    = std::tuple<long long, long long>;
        cpx::sql::Statement<TransactionParams, TransactionRow> transaction_stmt = {
            R"sql(
                SELECT total, paid_amount
                FROM transactions
                WHERE id = ? AND branch_id = ? AND status = 1
                  AND payment_status != 2
                  AND date(transaction_date) = date('now', 'localtime')
            )sql",
            {transaction_id, employee.branch_id},
        };
        auto transaction_rows = conn(transaction_stmt);
        if (transaction_rows.is_done())
            throw std::invalid_argument("payment-ready transaction not found");
        const auto [total, paid] = transaction_rows.get();
        transaction_rows.next();
        if (total <= 0 || amount != total - paid)
            throw std::invalid_argument("payment must settle the full remaining balance");

        using PaymentParams                                       = std::tuple<long long, long long, long long>;
        using EmptyRow                                            = std::tuple<>;
        cpx::sql::Statement<PaymentParams, EmptyRow> payment_stmt = {
            "INSERT INTO payments (transaction_id, method, amount) VALUES (?, ?, ?)",
            {transaction_id, static_cast<long long>(method), amount},
        };
        auto payment_rows = conn(payment_stmt);
        (void)payment_rows;

        using UpdateParams = std::tuple<long long, std::string_view, long long, long long>;
        using UpdateRow    = std::tuple<long long>;
        cpx::sql::Statement<UpdateParams, UpdateRow> update_stmt = {
            R"sql(
                UPDATE transactions
                SET paid_amount = paid_amount + ?,
                    payment_status = 2,
                    status = 2,
                    current_step = 4,
                    updated_at = datetime('now', 'localtime'),
                    updated_by = (SELECT id FROM employees WHERE nik = ?)
                WHERE id = ? AND branch_id = ? AND status = 1
                  AND payment_status != 2
                  AND date(transaction_date) = date('now', 'localtime')
                RETURNING id
            )sql",
            {amount, employee.nik, transaction_id, employee.branch_id},
        };
        auto update_rows = conn(update_stmt);
        if (update_rows.is_done())
            throw std::invalid_argument("payment-ready transaction not found");
        update_rows.next();
        conn.commit();
    } catch (...) {
        conn.cancel();
        throw;
    }
    co_return;
}

auto ile::Repository::cancel_transaction(const Employee &employee, long long transaction_id) -> boost::asio::awaitable<void> {
    require_transaction_operator(employee);
    auto [conn, release] = co_await writer.acquire();
    cpx::defer _         = release;
    conn.begin_transaction();
    try {
        using Params                                 = std::tuple<std::string_view, long long, long long>;
        using Row                                    = std::tuple<long long>;
        cpx::sql::Statement<Params, Row> cancel_stmt = {
            R"sql(
                UPDATE transactions
                SET status = 3,
                    current_step = 4,
                    updated_at = datetime('now', 'localtime'),
                    updated_by = (SELECT id FROM employees WHERE nik = ?)
                WHERE id = ? AND branch_id = ?
                  AND status IN (0, 1) AND payment_status = 0 AND paid_amount = 0
                  AND date(transaction_date) = date('now', 'localtime')
                RETURNING id
            )sql",
            {employee.nik, transaction_id, employee.branch_id},
        };
        auto cancel_rows = conn(cancel_stmt);
        if (cancel_rows.is_done())
            throw std::invalid_argument("open transaction not found");
        cancel_rows.next();
        conn.commit();
    } catch (...) {
        conn.cancel();
        throw;
    }
    co_return;
}

auto ile::Repository::update_transaction_photo(
    const Employee      &employee,
    long long            transaction_id,
    long long            transaction_item_id,
    MeasurementPhotoKind kind,
    std::string_view     image_path
) -> boost::asio::awaitable<void> {
    require_transaction_operator(employee);
    if (image_path.empty() || !image_path.starts_with("images/appraisal/"))
        throw std::invalid_argument("invalid measurement photo path");

    std::string column;
    switch (kind) {
    case MeasurementPhotoKind::Jewelry: column = "jewelry_photo"; break;
    case MeasurementPhotoKind::Scale: column = "scale_photo"; break;
    case MeasurementPhotoKind::Xrf: column = "xrf_photo"; break;
    default: throw std::invalid_argument("invalid measurement photo type");
    }

    auto [conn, release]                  = co_await writer.acquire();
    cpx::defer _                          = release;
    using Params                          = std::tuple<std::string_view, long long, long long, long long, long long>;
    using Row                             = std::tuple<long long>;
    cpx::sql::Statement<Params, Row> stmt = {
        "UPDATE transaction_items SET " + column + R"sql( = ?
            WHERE id = ? AND transaction_id = ?
              AND EXISTS (
                  SELECT 1 FROM transactions AS t
                    WHERE t.id = ? AND t.branch_id = ? AND t.status IN (0, 1)
                      AND t.payment_status = 0 AND t.paid_amount = 0
                     AND date(t.transaction_date) = date('now', 'localtime')
              )
            RETURNING id
        )sql",
        {image_path, transaction_item_id, transaction_id, transaction_id, employee.branch_id},
    };
    auto rows = conn(stmt);
    if (rows.is_done())
        throw std::invalid_argument("measurement item not found in an editable transaction");
    rows.next();
    refresh_transaction_total(conn, transaction_id);
    touch_transaction(conn, transaction_id, employee.nik);
    co_return;
}
