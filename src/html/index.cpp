module;

#include <mup/html.h>

module ile;
using namespace mup::html;

auto ile::html::Index(std::string content) -> std::string {
    return mup::html::html<(lang = "id")>(
        head<>{
            meta<(charset = "utf-8")>,
            meta<(name_ = "viewport", content_ = "width=device-width, initial-scale=1")>,
            meta<(name_ = "htmx-config", content_ = "{&quot;allowNestedOobSwaps&quot;:false}")>,
            link_<(rel = "icon", href = "favicon.png", type = "image/png")>,
            link_<(rel = "stylesheet", href = "styles.css")>,
            title<>{"ILE — I Love Emas"},
            script<(src = htmax_min_js, crossorigin = "anonymous")>{},
        },

        body<>{
            std::move(content),
        }
    );
}
