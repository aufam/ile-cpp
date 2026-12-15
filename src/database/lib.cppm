module;

#include <string_view>
#include <unordered_map>

export module ile:database;
import :domain;
import cpx.sqlite;


export namespace ile {
    struct Repository {
        std::unordered_map<long long, Employee>        employees;
        std::unordered_map<long long, Branch>          branches;
        std::unordered_map<long long, Session>         sessions;
        std::unordered_map<long long, Item>            items;
        std::unordered_map<long long, Price>           prices;
        std::unordered_map<long long, PriceList>       price_lists;
        std::unordered_map<long long, Payment>         payment;
        std::unordered_map<long long, Transaction>     transactions;
        std::unordered_map<long long, TransactionItem> transaction_items;
        std::unordered_map<long long, Attendance>      attendances;
    };

    struct Database : Repository {
        using Connection = cpx::sqlite3::Connection;

        Connection &conn;
        explicit Database(Connection &conn)
            : conn(conn) {}

        Employee *login(std::string_view employee_identity, std::string_view password);

        Employee *get_employee(std::string_view cookie_id);
    };
} // namespace ile
