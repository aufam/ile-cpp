#include <mup/html.h>

#include <string>

std::string StatCard(std::string label, std::string value, std::string detail, std::string icon, std::string tone) {
    using namespace mup::html;

    return article<>(
        (
            class_ = std::string("stat-card ") + tone,
            aria_label = label + ": " + value
        ),
        div_<(class_ = "stat-topline")>(
            span<(class_ = "k")>{label},
            span<(class_ = "stat-icon")>{icon}
        ),
        strong<(class_ = "v num")>{value},
        span<(class_ = "trend")>{detail}
    );
}
