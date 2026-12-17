
module;

#include <mup/html.h>

module ile;
using namespace mup::html;

auto ile::html::Toast(std::string content) -> std::string {
    return hx_partial<(id = "toast-host", class_ = "toast-host", aria_live = "polite")>{
        std::move(content),
    };
}
