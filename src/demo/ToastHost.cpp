#include <mup/html.h>

std::string ToastHost() {
    using namespace mup::html;

    return div_<(id = "toast-host", class_ = "toast-host", aria_live = "polite")>{};
}
