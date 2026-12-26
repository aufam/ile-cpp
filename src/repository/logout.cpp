module;

#include <boost/asio.hpp>

module ile;
import cpx;

auto ile::Repository::logout(std::string_view session_id) -> boost::asio::awaitable<void> {
    auto [conn, release] = co_await writer.acquire();
    cpx::defer _         = release;

    cpx::sql::Statement<std::tuple<std::string_view>> stmt = {
        R"sql(
            delete from sessions
            where session_id = ?
        )sql",
        {session_id},
    };

    conn(stmt);
    co_return;
}
