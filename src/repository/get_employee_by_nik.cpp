module;

#include <boost/asio.hpp>

module ile;
import cpx;

// just so that clangd not complaining on mac
static boost::asio::awaitable<void> foo [[maybe_unused]](ile::ConnectionPool &pool) {
    auto [conn, release] = co_await pool.acquire();
    cpx::defer _         = release;
}

auto ile::Repository::get_employee_by_nik(std::string_view nik) -> boost::asio::awaitable<Employee> {
    auto [conn, release] = co_await reader.acquire();
    cpx::defer _         = release;

    using Params = std::tuple<std::string_view>;
    using Row    = std::tuple<std::string_view, std::string_view, long long, std::optional<long long>>;

    cpx::sql::Statement<Params, Row> stmt = {
        R"sql(
            SELECT nik, name, role, branch_id
            FROM employees
            WHERE nik = ? AND is_active = 1
        )sql",
        {nik},
    };

    auto row = conn(stmt);
    if (row.is_done())
        throw std::invalid_argument("employee not found");

    Employee                 employee;
    long long                role;
    std::optional<long long> branch_id;
    std::tie(employee.nik, employee.name, role, branch_id) = row.get();
    employee.role                                          = static_cast<Role>(role);
    employee.branch_id                                     = branch_id.value_or(0);
    co_return employee;
}
