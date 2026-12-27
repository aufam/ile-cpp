module;

#include <boost/asio.hpp>

module ile;
import cpx;

// just so that clangd not complaining on mac
static boost::asio::awaitable<void> foo [[maybe_unused]](ile::ConnectionPool &pool) {
    auto [conn, release] = co_await pool.acquire();
    cpx::defer _         = release;
}

auto ile::Repository::get_employee(std::string_view session_id) -> boost::asio::awaitable<Employee> {
    auto [conn, release] = co_await reader.acquire();
    cpx::defer _         = release;

    using Params = std::tuple<std::string_view>;
    using Row    = std::tuple<std::string_view, std::string_view, long long, std::optional<long long>>;

    cpx::sql::Statement<Params, Row> stmt = {
        R"sql(
             select e.nik, e.name, e.role, e.branch_id
             from sessions s
             join employees e on e.id = s.employee_id
             where s.session_id = ? AND e.is_active = 1
        )sql",
        {session_id},
    };

    auto row = conn(stmt);
    if (row.is_done())
        throw std::invalid_argument("session not found");

    Employee                 em;
    long long                role;
    std::optional<long long> branch_id;

    std::tie(em.nik, em.name, role, branch_id) = row.get();
    em.role                                    = (Role)role;
    em.branch_id                               = branch_id.value_or(0);

    co_return em;
}
