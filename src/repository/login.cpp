module;

#include <boost/asio.hpp>
#include <boost/uuid.hpp>

module ile;
import cpx;
import fmt;

auto ile::Repository::login(std::string_view employee_identity, std::string_view password)
    -> boost::asio::awaitable<std::string> {
    std::string session_id = boost::uuids::to_string(boost::uuids::random_generator{}());

    auto [conn, release] = co_await writer.acquire();
    cpx::defer _         = release;

    using Params = std::tuple<std::string_view, std::string_view, std::string_view, std::string_view>;
    using Row    = std::tuple<long long>;

    cpx::sql::Statement<Params, Row> stmt = {
        R"sql(
            with employee as (
                select id
                from employees
                where (nik = ? or name = ?) and password = ? and is_active = 1
            )
            insert into sessions (session_id, employee_id)
            select ?, id
            from employee
            where (select count(*) from employee) = 1
            returning employee_id;
        )sql",
        {employee_identity, employee_identity, password, session_id},
    };

    auto row = conn(stmt);
    if (row.is_done()) {
        // No insert occurred. Could be zero or multiple matches.
        throw std::invalid_argument("user not found or multiple matches, try use NIK");
    }

    fmt::println("DEBUG login session = {}", session_id);
    co_return session_id;
}
