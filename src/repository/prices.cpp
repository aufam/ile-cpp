module;

#include <boost/asio.hpp>

module ile;
import cpx;

// just so that clangd not complaining on mac
static boost::asio::awaitable<void> foo [[maybe_unused]](ile::ConnectionPool &pool) {
    auto [conn, release] = co_await pool.acquire();
    cpx::defer _         = release;
}

auto ile::Repository::get_price_branches(const Employee &employee) -> boost::asio::awaitable<std::vector<PriceBranch>> {
    auto [conn, release]                  = co_await reader.acquire();
    cpx::defer _                          = release;
    using Params                          = std::tuple<long long, long long>;
    using Row                             = std::tuple<long long, std::string_view>;
    cpx::sql::Statement<Params, Row> stmt = {
        R"sql(
            SELECT id, name
            FROM branches
            WHERE (? IN (2, 3)) OR id = ?
            ORDER BY name
        )sql",
        {static_cast<long long>(employee.role), employee.branch_id},
    };

    std::vector<PriceBranch> branches;
    auto                     rows = conn(stmt);
    rows.for_each([&](long long id, std::string_view name) { branches.push_back({id, std::string(name)}); });
    co_return branches;
}

auto ile::Repository::get_branch_price_list(const Employee &employee, long long branch_id)
    -> boost::asio::awaitable<BranchPriceList> {
    if (branch_id <= 0)
        throw std::invalid_argument("select a branch");
    if (employee.role != Role::Management && employee.role != Role::HR && employee.branch_id != branch_id)
        throw std::invalid_argument("price list is outside the employee's branch");

    auto [conn, release] = co_await reader.acquire();
    cpx::defer _         = release;
    using Params         = std::tuple<long long>;
    using Row = std::tuple<long long, std::string_view, long long, std::string_view, std::string_view, std::string_view>;
    cpx::sql::Statement<Params, Row> branch_stmt = {
        R"sql(
            SELECT
                branch.id,
                branch.name,
                COALESCE(price_list.id, 0),
                COALESCE(price_list.effective_date, ''),
                COALESCE(price_list.created_at, ''),
                COALESCE(employee.name, '')
            FROM branches AS branch
            LEFT JOIN price_lists AS price_list
              ON price_list.id = (
                  SELECT candidate.id
                  FROM price_lists AS candidate
                  WHERE candidate.branch_id = branch.id
                    AND candidate.effective_date <= date('now', 'localtime')
                  ORDER BY candidate.effective_date DESC, candidate.created_at DESC, candidate.id DESC
                  LIMIT 1
              )
            LEFT JOIN employees AS employee ON employee.id = price_list.created_by
            WHERE branch.id = ?
        )sql",
        {branch_id},
    };

    auto branch_rows = conn(branch_stmt);
    if (branch_rows.is_done())
        throw std::invalid_argument("branch not found");

    BranchPriceList  price_list;
    std::string_view branch_name, effective_date, created_at, created_by;
    std::tie(price_list.branch_id, branch_name, price_list.id, effective_date, created_at, created_by) = branch_rows.get();
    price_list.branch_name                                                                             = branch_name;
    price_list.effective_date                                                                          = effective_date;
    price_list.created_at                                                                              = created_at;
    price_list.created_by                                                                              = created_by;
    branch_rows.next();

    using ItemParams = std::tuple<long long>;
    using ItemRow    = std::tuple<long long, std::string_view, std::string_view, double, long long, long long>;
    cpx::sql::Statement<ItemParams, ItemRow> items_stmt = {
        R"sql(
            SELECT
                item.id, item.name, item.variant, item.purity, item.unit,
                COALESCE(price.price, 0)
            FROM items AS item
            LEFT JOIN prices AS price
              ON price.item_id = item.id AND price.price_list_id = ?
            ORDER BY item.type, item.category, item.name, item.variant
        )sql",
        {price_list.id},
    };
    auto item_rows = conn(items_stmt);
    item_rows.for_each(
        [&](long long item_id, std::string_view name, std::string_view variant, double purity, long long unit, long long price) {
            price_list.items.push_back({
                item_id,
                std::string(name),
                std::string(variant),
                purity,
                static_cast<WeightUnit>(unit),
                price,
            });
        }
    );

    co_return price_list;
}

auto ile::Repository::publish_branch_prices(
    const Employee &employee, long long branch_id, const std::vector<PriceUpdate> &updates
) -> boost::asio::awaitable<void> {
    if (employee.role != Role::Management && employee.role != Role::HR &&
        (employee.role != Role::BranchLeader || employee.branch_id != branch_id))
        throw std::invalid_argument("only Management, HR, or this branch's leader can update prices");
    if (branch_id <= 0 || updates.empty())
        throw std::invalid_argument("price update must include a branch and at least one item");

    for (std::size_t i = 0; i < updates.size(); ++i) {
        if (updates[i].price <= 0)
            throw std::invalid_argument("prices must be greater than zero");
        for (std::size_t j = i + 1; j < updates.size(); ++j)
            if (updates[i].item_id == updates[j].item_id)
                throw std::invalid_argument("each catalog item can only appear once per price update");
    }

    auto [conn, release] = co_await writer.acquire();
    cpx::defer _         = release;
    conn.begin_transaction();
    try {
        long long previous_price_list_id                       = 0;
        using BranchParams                                     = std::tuple<long long>;
        using IdRow                                            = std::tuple<long long>;
        cpx::sql::Statement<BranchParams, IdRow> previous_stmt = {
            R"sql(
                SELECT id
                FROM price_lists
                WHERE branch_id = ? AND effective_date <= date('now', 'localtime')
                ORDER BY effective_date DESC, created_at DESC, id DESC
                LIMIT 1
            )sql",
            {branch_id},
        };
        auto previous_rows = conn(previous_stmt);
        if (!previous_rows.is_done()) {
            std::tie(previous_price_list_id) = previous_rows.get();
            previous_rows.next();
        }

        using CreateParams                                   = std::tuple<long long, std::string_view>;
        cpx::sql::Statement<CreateParams, IdRow> create_stmt = {
            R"sql(
                INSERT INTO price_lists (branch_id, effective_date, created_at, created_by)
                SELECT ?, date('now', 'localtime'), datetime('now', 'localtime'), employee.id
                FROM employees AS employee
                WHERE employee.nik = ?
                RETURNING id
            )sql",
            {branch_id, employee.nik},
        };
        auto create_rows = conn(create_stmt);
        if (create_rows.is_done())
            throw std::invalid_argument("employee or branch not found");
        long long new_price_list_id = 0;
        std::tie(new_price_list_id) = create_rows.get();
        create_rows.next();

        if (previous_price_list_id > 0) {
            using CopyParams                                    = std::tuple<long long, long long>;
            using EmptyRow                                      = std::tuple<>;
            cpx::sql::Statement<CopyParams, EmptyRow> copy_stmt = {
                R"sql(
                    INSERT INTO prices (price_list_id, item_id, price)
                    SELECT ?, item_id, price
                    FROM prices
                    WHERE price_list_id = ?
                )sql",
                {new_price_list_id, previous_price_list_id},
            };
            auto copy_rows = conn(copy_stmt);
            (void)copy_rows;
        }

        using UpdateParams                                       = std::tuple<long long, long long, long long>;
        using UpdateRow                                          = std::tuple<long long>;
        cpx::sql::Statement<UpdateParams, UpdateRow> update_stmt = {
            "UPDATE prices SET price = ? WHERE price_list_id = ? AND item_id = ? RETURNING id",
            {},
        };
        using InsertParams                                      = std::tuple<long long, long long, long long>;
        using EmptyRow                                          = std::tuple<>;
        cpx::sql::Statement<InsertParams, EmptyRow> insert_stmt = {
            "INSERT INTO prices (price_list_id, item_id, price) VALUES (?, ?, ?)",
            {},
        };
        for (const auto &update : updates) {
            update_stmt.params = {update.price, new_price_list_id, update.item_id};
            auto update_rows   = conn(update_stmt);
            if (update_rows.is_done()) {
                insert_stmt.params = {new_price_list_id, update.item_id, update.price};
                auto insert_rows   = conn(insert_stmt);
                (void)insert_rows;
            } else {
                update_rows.next();
            }
        }

        conn.commit();
    } catch (...) {
        conn.cancel();
        throw;
    }
    co_return;
}
