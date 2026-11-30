#pragma once

#include "../main.h"
#include <cpx/sql/sqlite3.h>

namespace database {
    std::optional<Employee> get_employee(cpx::sqlite3::Connection &, const std::string &session_id);
}
