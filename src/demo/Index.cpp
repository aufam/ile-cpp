#include <mup/html.h>

#include <string>

std::string Dashboard(std::string currentRole = "Branch Staff");

// GET /
std::string Index() {
    using namespace mup::html;

    return html<(lang = "id")>(
        head<>(
            meta<(charset = "utf-8")>,
            meta<(name_ = "viewport", content_ = "width=device-width, initial-scale=1")>,
            meta<(name_ = "htmx-config", content_ = "{&quot;allowNestedOobSwaps&quot;:false}")>,
            link_<(rel = "icon", href = "favicon.png", type = "image/png")>,
            link_<(rel = "stylesheet", href = "styles.css")>,
            title<>{"ILE — I Love Emas"},
            script<(defer, src = "htmx.min.js")>{},
            script<(defer, src = "hx-ws.min.js")>{}
        ),
        body<>(Dashboard("Branch Staff"))
    );
}
