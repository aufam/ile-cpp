module;

#include <mup/html.h>

module ile;
using namespace mup::html;

auto ile::html::Dashboard(const Employee &em, const Branch &b) -> std::string {
    return App(Page::Dashboard, em, b, "TODO");
}
