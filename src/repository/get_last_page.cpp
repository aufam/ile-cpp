module;

#include <string_view>
#include <stdexcept>
#include <mutex>

module ile;
import fmt;

auto ile::Repository::get_last_page(std::string_view session_id) -> Page {
    std::lock_guard<std::mutex> lock(mtx);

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
    return (Page)page;
}
