#include <mup/html.h>

#include <string>

std::string Header(std::string pageTitle, std::string subtitle, std::string currentRole) {
    using namespace mup::html;
    const std::string userName =
        currentRole == "Management" ? "Mira Pratama" :
        currentRole == "Branch Leader" ? "Budi Santoso" : "Rani Amelia";

    return header<(class_ = "topbar")>(
        div_<(class_ = "topbar-heading")>(
            span<(class_ = "breadcrumb")>{"ILE / Operasional"},
            h1<>{pageTitle},
            p<(class_ = "sub")>{subtitle}
        ),
        div_<(class_ = "spacer")>{},
        div_<(class_ = "topbar-branch")>(
            span<(class_ = "branch-avatar")>{"BDG"},
            span<>(
                strong<(id = "active-branch-name")>(currentRole == "Management" ? "Seluruh cabang" : "Bandung — Dago"),
                small<>{"Senin, 27 November 2026"}
            ),
            span<(class_ = "branch-chevron")>{"⌄"}
        ),
        form<>(
            (class_ = "demo-identity",
             hx_get = "demo/session",
             hx_target = "#app-shell",
             hx_swap = "outerHTML",
             hx_trigger = "change"),
            label<(for_ = "demo-user-switcher")>{"AKUN DEMO"},
            mup::html::select<(id = "demo-user-switcher", class_ = "select", name_ = "userId", aria_label = "Pilih akun demo")>(
                option<>((value = "EMP-018", selected = currentRole == "Branch Staff"), "Rani · Branch Staff"),
                option<>((value = "EMP-001", selected = currentRole == "Branch Leader"), "Budi · Branch Leader"),
                option<>((value = "EMP-100", selected = currentRole == "Management"), "Mira · Management")
            )
        ),
        button<>(
            (id = "management-refresh",
             class_ = "btn secondary sm role-management-only",
             type = "button",
             hx_get = "demo/refresh",
             hx_target = "#page-content",
             hx_swap = "innerHTML",
             aria_label = "Refresh data"),
            "↻ Refresh"
        ),
        span<>(
            (id = "realtime-indicator", class_ = "pill live role-branch-only"),
            span<(class_ = "dot")>{},
            "Demo live"
        ),
        button<(class_ = "icon-button", type = "button", aria_label = "Buka notifikasi")>(
            hx_get = "demo/notifications/panel",
            hx_target = "#notification-panel",
            hx_swap = "outerHTML",
            span<>{"♧"},
            span<(id = "notification-count", class_ = "notification-count")>{"3"}
        ),
        button<>(
            (id = "header-user-avatar",
             class_ = "header-avatar logout-button",
             type = "button",
              hx_post = "demo/auth/logout",
              hx_target = "body",
              hx_swap = "innerHTML",
             aria_label = "Keluar dari akun demo"),
            std::string(1, userName.front()) + userName.substr(userName.find(' ') + 1, 1)
        )
    );
}
