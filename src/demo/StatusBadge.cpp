#include <mup/html.h>

#include <string>

std::string StatusBadge(std::string label, std::string tone) {
    using namespace mup::html;

    return span<>(
        (class_ = std::string("badge ") + tone),
        span<(class_ = "dot")>{},
        label
    );
}
