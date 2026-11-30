#include "database.h"

std::optional<Employee> database::get_employee(cpx::sqlite3::Connection &db, const std::string &session_id) {
    cpx::sql::Statement<> stmt{
        R"sql(
            select ()

        )sql",
    };
}
