#include <mup/html.h>

std::string NavigationItem(std::string label, std::string icon, std::string route, bool active) {
    using namespace mup::html;

    return a<>(
        (class_       = std::string(active ? "nav-item active" : "nav-item"),
         href         = route,
         hx_get       = route,
         hx_target    = "#app-shell",
         hx_swap      = "outerHTML",
         hx_push_url  = route,
         aria_current = std::string(active ? "page" : "false"),
         aria_label   = label),
        span<>((class_ = "nav-icon"), icon),
        span<>((class_ = "nav-label-long"), label)
    );
}
