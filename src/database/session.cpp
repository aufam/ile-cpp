module;

#include <string>

module ile.database;

Session database::session::create(
    cpx::sqlite3::Connection &db, Cache &cache, const Employee &employee, const std::string &session_id, Page page
) {
    cpx::sql::Statement<std::tuple<std::string_view, long long, long long>> stmt{
        R"sql(
            insert into sessions (session_id, employee_id, last_page)
            values (?, ?, ?)
            on conflict (session_id)
            do update set
                employee_id = excluded.employee_id,
                last_page = excluded.last_page;
        )sql",
        {session_id, employee.id, (long long)page},
    };

    auto row = db(stmt);
    auto id  = row.get_last_insert_rowid();

    Session session = {
        .id          = id,
        .session_id  = session_id,
        .employee_id = employee.id,
        .last_page   = page,
    };

    cache.sessions[session.id] = session;

    return session;
}

Session database::session::get(cpx::sqlite3::Connection &db, Cache &cache, const std::string &session_id) {
    cpx::sql::Statement<std::tuple<std::string_view>, std::tuple<long long, std::string, long long, long long>> stmt{
        R"sql(
            select (sessions.id, sessions.session_id, sessions.employee_id, sessions.last_page)
            from sessions
            where sessions.session_id = ?
        )sql",
        {session_id},
    };

    auto row = db(stmt);

    Session session;

    long long page;
    std::tie(session.id, session.session_id, session.employee_id, page) = row.get();

    session.last_page = Page(page);

    cache.sessions[session.id] = session;

    if (cache.employees.count(session.employee_id) == 0) {
        cpx::sql::Statement<std::tuple<std::string_view>, std::tuple<long long, std::string, long long, long long>> stmt{
            R"sql(
                select (employees.id, employees.session_id, sessions.employee_id, sessions.last_page)
                from employees
                where employees.id = ?
            )sql",
            {session_id},
        };
    }

    return session;
}
