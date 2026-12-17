module;

#include <string_view>
#include <mutex>

export module ile:repository;
import :domain;
import cpx.sqlite;


export namespace ile {
    struct Repository {
        using Connection = cpx::sqlite3::Connection;

        Connection conn;
        std::mutex mtx;

        std::string login(std::string_view employee_identity, std::string_view password);
        void        logout(std::string_view session_id);

        Employee get_employee(std::string_view session_id);
        Branch   get_branch(long long branch_id);

        Page get_last_page(std::string_view session_id);
    };
} // namespace ile
