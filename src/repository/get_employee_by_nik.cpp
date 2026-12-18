module;

#include <optional>
#include <stdexcept>
#include <string_view>
#include <tuple>
#include <mutex>

module ile;

auto ile::Repository::get_employee_by_nik(std::string_view nik) -> Employee {
    std::lock_guard<std::mutex> lock(mtx);

    using Params = std::tuple<std::string_view>;
    using Row    = std::tuple<std::string_view, std::string_view, long long, std::optional<long long>>;

    cpx::sql::Statement<Params, Row> stmt = {
        R"sql(
            SELECT nik, name, role, branch_id
            FROM employees
            WHERE nik = ?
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
    return employee;
}
