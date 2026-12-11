module;

#include <string>

export module ile.database;
import cpx.sqlite;
import ile;

export namespace database::session {
    Session
    create(cpx::sqlite3::Connection &db, Cache &cache, const Employee &, const std::string &session_id, Page = Page::Dashboard);

    Session get(cpx::sqlite3::Connection &db, Cache &cache, const std::string &session_id);
    Session update_last_page(cpx::sqlite3::Connection &db, Cache &cache, const std::string &session_id, Page page);
} // namespace database::session
