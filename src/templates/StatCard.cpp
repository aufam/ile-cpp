module;

#include <mup/html.h>

module ile.templates;

std::string templates::StatCard(
    std::string id, std::string label, std::string value, std::string detail, std::string icon, std::string tone
) {
    using namespace mup::html;

    return article<>(
        (class_ = "stat-card " + tone, id_ = id, aria_label = label + ": " + value),

        div_<(class_ = "stat-topline")>{
            span<(class_ = "k")>{label},
            span<(class_ = "stat-icon")>{icon},
        },

        strong<(class_ = "v num")>{
            value,
        },

        span<(class_ = "trend")>{
            detail,
        }
    );
}
