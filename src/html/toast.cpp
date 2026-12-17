
module;

#include <mup/html.h>

module ile;
using namespace mup::html;

auto ile::html::Toast(std::string content) -> std::string {
    return hx_partial<(hx_target = "#toast-host")>{
        std::move(content),
    };
}
