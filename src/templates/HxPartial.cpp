module;

#include <mup/html.h>

module ile.templates;

template <mup::Attr... attr>
using hx_partial = mup::Element<true, "hx-partial", attr...>;

std::string templates::HxPartial(const std::string &target, std::string content) {
    using namespace mup::html;

    return hx_partial<>{
        (hx_target = target, hx_swap = "outerHTML"),
        std::move(content),
    };
}
