#include <mup/html.h>

#include <string>

std::string ToastMessage(std::string title, std::string message, std::string tone) {
    using namespace mup::html;

    return div_<>(
        (class_ = std::string("toast ") + tone, role = "status", hx_swap_oob = "beforeend:#toast-host"),
        strong<>{title},
        p<>{message}
    );
}
