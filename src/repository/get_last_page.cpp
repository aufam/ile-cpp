module;

#include <boost/asio.hpp>

module ile;
import cpx;
import fmt;

auto ile::Repository::get_last_page(std::string_view session_id) -> boost::asio::awaitable<Page> {
    auto [conn, release] = co_await reader.acquire();
    cpx::defer _         = release;

    using Params = std::tuple<std::string_view>;
    using Row    = std::tuple<long long>;

    cpx::sql::Statement<Params, Row> stmt = {
        R"sql(
            select last_page
            from sessions
            where session_id = ?
        )sql",
        {session_id},
    };

    fmt::println("DEBUG get_last_page session = {}", session_id);

    auto row = conn(stmt);
    if (row.is_done())
        throw std::invalid_argument("session not found");

    auto [page] = row.get();
    co_return (Page)page;
}
