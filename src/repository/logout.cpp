module;

#include <string_view>
#include <mutex>

module ile;

void ile::Repository::logout(std::string_view session_id) {
    std::lock_guard<std::mutex> lock(mtx);

    cpx::sql::Statement<std::tuple<std::string_view>> stmt = {
        R"sql(
            delete from sessions
            where session_id = ?
        )sql",
        {session_id},
    };

    conn(stmt);
}
