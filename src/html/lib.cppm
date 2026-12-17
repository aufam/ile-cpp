module;

#include <string>

export module ile:html;
import :domain;

namespace ile::html {
    std::string Index(std::string content);
    std::string App(Page, const Employee &, const Branch &, std::string content);

    // components
    std::string navigation(Page, bool active);
    // more components here...
} // namespace ile::html

// pages
export namespace ile::html {
    std::string Login();
    std::string Dashboard(const Employee &, const Branch &);
} // namespace ile::html

// hx partial
export namespace ile::html {
    std::string Toast(std::string content);
} // namespace ile::html
