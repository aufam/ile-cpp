module;

#include <mup/html.h>

module ile.templates;

std::string templates::StatusBadge(std::string label, std::string tone) {
    using namespace mup::html;

    return span<>((class_ = std::string("badge ") + tone), span<(class_ = "dot")>{}, label);
}
