module;

#include <mup/html.h>

module ile;
using namespace mup::html;

auto ile::html::App(Page page, const Employee &employee, const Branch &branch, std::string content) -> std::string {
    const std::string role_name = employee.role == Role::Management     ? "Management"
                                  : employee.role == Role::BranchLeader ? "Branch Leader"
                                  : employee.role == Role::BranchLeader ? "Branch Staff"
                                                                        : "HR";

    const std::string branch_name = employee.role == Role::Management ? "Seluruh cabang" : branch.name;
    const std::string initials    = employee.name.substr(0, 1) + employee.name.substr(employee.name.find(' ') + 1, 1);

    std::string page_title, subtitle;
    switch (page) {
        // TODO assign relevant page_title and subtitle here
    }

    std::string app = div_<>(
        (id = "app-shell", class_ = "app-shell", data_role = role_name),

        aside<(class_ = "shell-side")>{
            a<(class_ = "shell-brand", href = "dashboard")>(
                img<(src = "favicon.png", alt = "ILE — I Love Emas")>,
                span<>{
                    b<>{"I LOVE EMAS"},
                    span<>{"OPERASIONAL CABANG"},
                }
            ),

            div_<(class_ = "branch-switcher")>(
                span<(class_ = "branch-switcher-label")>{"CABANG AKTIF"},
                strong<>{branch_name},
                span<(class_ = "branch-chevron")>{"⌄"}
            ),

            nav<(class_ = "side-nav", aria_label = "Navigasi utama")>(
                p<(class_ = "nav-section-label")>{"MENU UTAMA"},
                // TODO: role specific pages
                navigation(Page::Dashboard, page == Page::Dashboard),
                navigation(Page::Transactions, page == Page::Transactions),
                navigation(Page::Queue, page == Page::Queue),
                navigation(Page::Attendance, page == Page::Attendance),
                navigation(Page::Calendar, page == Page::Calendar),
                navigation(Page::Performance, page == Page::Performance),
                navigation(Page::Employees, page == Page::Employees),
                navigation(Page::Prices, page == Page::Prices),
                navigation(Page::Notifications, page == Page::Notifications),
                mup::when(
                    employee.role != Role::BranchStaff, [&]() { return navigation(Page::Branches, page == Page::Branches); }
                ),
                mup::when(
                    employee.role != Role::Management || employee.role != Role::HR,
                    [&]() { return navigation(Page::Presentation, page == Page::Presentation); }
                ),

                div_<(class_ = "nav-gap")>{},
                div_<(class_ = "sidebar-live role-branch-only")>{
                    span<(class_ = "live-pulse")>{},
                    span<>(strong<>{"Sinkronisasi cabang"}, small<>{"Pola WebSocket demo"}),
                },

                div_<(class_ = "shell-user")>{
                    span<(class_ = "avatar")>{initials},
                    span<(class_ = "who")>(b<>{employee.name}, span<>{role_name}),
                    button<(class_ = "user-menu", type = "button", hx_post = "logout", aria_label = "Keluar")>{"⋯"}
                }
            ),
        },

        div_<(class_ = "shell-main")>(
            header<(class_ = "topbar")>(
                div_<(class_ = "topbar-heading")>(
                    span<(class_ = "breadcrumb")>{"ILE / Operasional"}, h1<>{page_title}, p<(class_ = "sub")>{subtitle}
                ),
                div_<(class_ = "spacer")>{},
                div_<(class_ = "topbar-branch")>(
                    span<(class_ = "branch-avatar")>{
                        employee.role == Role::Management ? "Management"
                        : employee.role == Role::HR       ? "HR"
                                                          : branch.name
                    },
                    span<>(strong<>{branch_name}, small<>{"Cabang aktif"})
                )

                // TODO implement notifications
            ),
            main<(id = "page-content", class_ = "page", tabindex = "-1")>{std::move(content)},
            nav<(class_ = "mobile-nav", aria_label = "Navigasi mobile")>(
                navigation(Page::Dashboard, page == Page::Dashboard),
                navigation(Page::Transactions, page == Page::Transactions),
                navigation(Page::Attendance, page == Page::Attendance),
                navigation(Page::Performance, page == Page::Performance)
                // TODO: others?
            )
        ),
        div_<(id = "notification-panel", class_ = "notification-panel", hidden)>{},
        div_<(id = "modal-container", aria_live = "polite")>{},
        div_<(id = "toast-host", class_ = "toast-host", aria_live = "polite")>{}
    );

    return Index(std::move(app));
}
