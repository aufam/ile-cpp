module;

#include <mup/html.h>

module ile.templates;

std::string templates::HxPartial(const std::string &target, std::string content) {
    using namespace mup::html;

    return hx_partial<>{
        (hx_target = target, hx_swap = "outerHTML"),
        std::move(content),
    };
}
