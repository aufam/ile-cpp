#include <mup/html.h>

#include <string>

std::string Sidebar(std::string currentPage, std::string currentRole);
std::string Header(std::string pageTitle, std::string subtitle, std::string currentRole);
std::string BottomNavigation(std::string currentPage);
std::string ModalHost();
std::string ToastHost();
std::string NotificationPanel();

// Shell fragments are returned by relative demo-page requests.
std::string AppShell(std::string currentPage, std::string pageTitle, std::string subtitle, std::string pageContent, std::string currentRole) {
    using namespace mup::html;

    mup::RuntimeAttr websocketAttribute{""};
    if (currentRole != "Management") {
        websocketAttribute = {"hx-ws:connect=\"ws/branch/bandung-dago\""};
    }

    return div_<>(
        (
            id = "app-shell",
            class_ = "app-shell",
            mup::RuntimeAttr{"data-role=\"" + currentRole + "\""},
            websocketAttribute
        ),
        Sidebar(currentPage, currentRole),
        div_<(class_ = "shell-main")>(
            Header(pageTitle, subtitle, currentRole),
            main_<(id = "page-content", class_ = "page", tabindex = "-1")>{pageContent},
            BottomNavigation(currentPage)
        ),
        NotificationPanel(),
        ModalHost(),
        ToastHost()
    );
}
