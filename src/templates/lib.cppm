module;

#include <string>

export module ile.templates;
import ile;

export namespace templates {
    std::string Index(std::string body);

    std::string Login();

    std::string Dashboard(const Employee &, const Branch &, const Stats &);
} // namespace templates


namespace templates {
    std::string AppShell(std::string current_page, std::string page_title, std::string subtitle, std::string page_content);

    std::string
    StatCard(std::string id, std::string label, std::string value, std::string detail, std::string icon, std::string tone);

    std::string StatusBadge(std::string label, std::string tone);
} // namespace templates
