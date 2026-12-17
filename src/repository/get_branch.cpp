module;

#include <string_view>
#include <optional>
#include <stdexcept>
#include <mutex>

module ile;

auto ile::Repository::get_branch(long long branch_id) -> Branch {
    std::lock_guard<std::mutex> lock(mtx);

    using Params = std::tuple<long long>;
    using Row    = std::tuple<std::string_view, std::optional<long long>, double, double, std::string_view>;

    cpx::sql::Statement<Params, Row> stmt = {
        R"sql(
            select name, leader_id, latitude, longitude, map
            from branches
            where id = ?
        )sql",
        {branch_id},
    };

    auto row = conn(stmt);
    if (row.is_done())
        throw std::invalid_argument("branch not found");

    Branch                   b;
    std::optional<long long> leader_id;

    std::tie(b.name, leader_id, b.latitude, b.longitude, b.map) = row.get();
    b.leader_id                                                 = leader_id.value_or(0);

    return b;
}
