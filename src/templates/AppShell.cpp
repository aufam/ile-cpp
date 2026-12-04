module;

#include <mup/html.h>

#include <string>

module ile.templates;

std::string templates::AppShell(
    std::string     current_page,
    std::string     page_title,
    std::string     subtitle,
    std::string     page_content,
    const Employee &employee,
    const Branch   &branch
) {
    using namespace mup::html;

    const std::string role_name   = employee.role == Role::Management     ? "Management"
                                    : employee.role == Role::BranchLeader ? "Branch Leader"
                                                                          : "Branch Staff";
    const std::string branch_name = employee.role == Role::Management ? "Seluruh cabang" : branch.name;
    const std::string initials    = employee.name.substr(0, 1) + employee.name.substr(employee.name.find(' ') + 1, 1);

    auto navigation_link = [](std::string label, std::string icon, std::string route, std::string active_page) -> std::string {
        using namespace mup::html;

        const bool active = active_page == route;
        return a<>(
            (class_       = std::string("nav-item ") + (active ? "active" : ""),
             href         = route,
             hx_get       = route,
             hx_target    = "#app-shell",
             hx_swap      = "outerHTML",
             hx_push_url  = route,
             aria_current = std::string(active ? "page" : "false")),
            span<(class_ = "nav-icon")>{icon},
            span<(class_ = "nav-label-long")>{label}
        );
    };

    std::string links;
    links += navigation_link("Ringkasan", "◈", "dashboard", current_page);
    links += navigation_link("Transaksi", "◆", "transactions", current_page);
    links += navigation_link("Antrian Transaksi", "≋", "queue", current_page);
    links += static_cast<std::string>(p<(class_ = "nav-section-label nav-section-spaced")>{"TIM & OPERASIONAL"});
    links += navigation_link("Absensi", "◷", "attendance", current_page);
    links += navigation_link("Kalender Absensi", "▦", "attendance/calendar", current_page);
    links += navigation_link("Kinerja", "↗", "performance", current_page);
    links += navigation_link("Karyawan", "♙", "employees", current_page);
    links += navigation_link("Harga Produk", "◈", "prices", current_page);
    links += navigation_link("Notifikasi", "♧", "notifications", current_page);

    if (employee.role != Role::BranchStaff) {
        links += navigation_link("Cabang", "⌂", "branches", current_page);
    }
    if (employee.role != Role::Management) {
        links += navigation_link("Presentasi Produk", "◇", "presentation", current_page);
    }

    const mup::RuntimeAttr websocket_attribute =
        employee.role == Role::Management ? mup::RuntimeAttr{""}
                                          : mup::RuntimeAttr{"hx-ws:connect=\"ws/branch/" + std::to_string(branch.id) + "\""};

    std::string role_control;
    if (employee.role == Role::Management) {
        role_control = button<(
            class_ = "btn secondary sm", type = "button", hx_get = "refresh", hx_target = "#page-content", hx_swap = "innerHTML"
        )>{"↻ Refresh"};
    } else {
        role_control = span<(class_ = "pill live")>(span<(class_ = "dot")>{}, "Demo live");
    }

    return div_<>(
        (id = "app-shell", class_ = "app-shell", mup::RuntimeAttr{"data-role=\"" + role_name + "\""}, websocket_attribute),
        aside<(class_ = "shell-side")>(
            a<(
                class_ = "shell-brand", href = "dashboard", hx_get = "dashboard", hx_target = "#app-shell", hx_swap = "outerHTML"
            )>(img<(src = "favicon.png", alt = "ILE — I Love Emas")>, span<>(b<>{"I LOVE EMAS"}, span<>{"OPERASIONAL CABANG"})),
            div_<(class_ = "branch-switcher")>(
                span<(class_ = "branch-switcher-label")>{"CABANG AKTIF"},
                strong<>{branch_name},
                span<(class_ = "branch-chevron")>{"⌄"}
            ),
            nav<(class_ = "side-nav", aria_label = "Navigasi utama")>(
                p<(class_ = "nav-section-label")>{"MENU UTAMA"},
                links,
                div_<(class_ = "nav-gap")>{},
                div_<(class_ = "sidebar-live role-branch-only")>(
                    span<(class_ = "live-pulse")>{}, span<>(strong<>{"Sinkronisasi cabang"}, small<>{"Pola WebSocket demo"})
                ),
                div_<(class_ = "shell-user")>(
                    span<(class_ = "avatar")>{initials},
                    span<(class_ = "who")>(b<>{employee.name}, span<>{role_name}),
                    button<(
                        class_     = "user-menu",
                        type       = "button",
                        hx_post    = "logout",
                        hx_target  = "body",
                        hx_swap    = "innerHTML",
                        aria_label = "Keluar"
                    )>{"⋯"}
                )
            )
        ),
        div_<(class_ = "shell-main")>(
            header<(class_ = "topbar")>(
                div_<(class_ = "topbar-heading")>(
                    span<(class_ = "breadcrumb")>{"ILE / Operasional"}, h1<>{page_title}, p<(class_ = "sub")>{subtitle}
                ),
                div_<(class_ = "spacer")>{},
                div_<(class_ = "topbar-branch")>(
                    span<(class_ = "branch-avatar")>{employee.role == Role::Management ? "ILE" : std::to_string(branch.id)},
                    span<>(strong<>{branch_name}, small<>{"Cabang aktif"})
                ),
                form<>(
                    (class_     = "demo-identity",
                     hx_get     = "session",
                     hx_target  = "#app-shell",
                     hx_swap    = "outerHTML",
                     hx_trigger = "change"),
                    label<(for_ = "demo-role")>{"AKUN DEMO"},
                    mup::html::select<(id = "demo-role", class_ = "select", name_ = "user_id")>(
                        option<>((value = "EMP-018", selected_ = employee.id == 18), "Rani · Branch Staff"),
                        option<>((value = "EMP-001", selected_ = employee.id == 1), "Budi · Branch Leader"),
                        option<>((value = "EMP-100", selected_ = employee.id == 100), "Mira · Management")
                    )
                ),
                role_control,
                button<(
                    class_     = "icon-button",
                    type       = "button",
                    aria_label = "Buka notifikasi",
                    hx_get     = "notifications/panel",
                    hx_target  = "#notification-panel",
                    hx_swap    = "outerHTML"
                )>{"♧"}
            ),
            main<(id = "page-content", class_ = "page", tabindex = "-1")>{page_content},
            nav<(class_ = "mobile-nav", aria_label = "Navigasi mobile")>(
                navigation_link("Ringkasan", "◈", "dashboard", current_page),
                navigation_link("Transaksi", "◆", "transactions", current_page),
                navigation_link("Absensi", "◷", "attendance", current_page),
                navigation_link("Kinerja", "↗", "performance", current_page),
                navigation_link("Lainnya", "•••", "employees", current_page)
            )
        ),
        div_<(id = "notification-panel", class_ = "notification-panel", hidden)>{},
        div_<(id = "modal-container", aria_live = "polite")>{},
        div_<(id = "toast-host", class_ = "toast-host", aria_live = "polite")>{}
    );
}
