module;

#include <string>
#include <utility>

#include <mup/html.h>

module ile;
using namespace mup::html;

static auto role_name(ile::Role role) -> std::string {
    switch (role) {
    case ile::Role::Management: return "Management";
    case ile::Role::BranchLeader: return "Branch Leader";
    case ile::Role::BranchStaff: return "Branch Staff";
    case ile::Role::HR: return "HR";
    }

    return "Employee";
}

static auto branch_name(ile::Role role, const ile::Branch &branch) -> std::string {
    if (role == ile::Role::Management || role == ile::Role::HR)
        return "All branches";

    return branch.name;
}

static auto initials(const std::string &name) -> std::string {
    const auto first = name.find_first_not_of(' ');
    if (first == std::string::npos)
        return "?";

    const auto last      = name.find_last_not_of(' ');
    const auto separator = name.find(' ', first);
    if (separator == std::string::npos || separator > last)
        return name.substr(first, 1);

    return name.substr(first, 1) + name.substr(last, 1);
}

static auto page_copy(ile::Page page, std::string &title, std::string &subtitle) -> void {
    switch (page) {
    case ile::Page::Dashboard:
        title    = "Dashboard";
        subtitle = "Today's sales, purchases, and transaction recap.";
        break;
    case ile::Page::Transactions:
        title    = "Transaction History";
        subtitle = "Review transactions for your branch or organization.";
        break;
    case ile::Page::Queue:
        title    = "Transaction Queue";
        subtitle = "Review transactions awaiting follow-up.";
        break;
    case ile::Page::Attendance:
        title    = "Attendance";
        subtitle = "Review attendance records.";
        break;
    case ile::Page::Calendar:
        title    = "Attendance Calendar";
        subtitle = "Review attendance schedules and history.";
        break;
    case ile::Page::Performance:
        title    = "Performance";
        subtitle = "Review employee and branch performance.";
        break;
    case ile::Page::Employees:
        title    = "Add Employee";
        subtitle = "Create employee accounts and manage access.";
        break;
    case ile::Page::Prices:
        title    = "Catalog";
        subtitle = "Review and update daily branch prices.";
        break;
    case ile::Page::Notifications:
        title    = "Notifications";
        subtitle = "Important operational updates.";
        break;
    case ile::Page::Branches:
        title    = "Branches";
        subtitle = "Review branch information.";
        break;
    case ile::Page::Presentation:
        title    = "Presentation";
        subtitle = "Prepare appraisal results for customers.";
        break;
    }
}

auto ile::html::App(Page page, const Employee &employee, const Branch &branch, std::string content) -> std::string {
    std::string page_title, subtitle;
    page_copy(page, page_title, subtitle);
    return App(page, employee, branch, std::move(content), std::move(page_title), std::move(subtitle));
}

auto ile::html::App(
    Page page, const Employee &employee, const Branch &branch, std::string content, std::string page_title, std::string subtitle
) -> std::string {
    return App(page, employee, branch, std::move(content), std::move(page_title), std::move(subtitle), false);
}

auto ile::html::App(
    Page            page,
    const Employee &employee,
    const Branch   &branch,
    std::string     content,
    std::string     page_title,
    std::string     subtitle,
    bool            customer_entry_active
) -> std::string {
    const std::string employee_role     = ::role_name(employee.role);
    const std::string active_branch     = ::branch_name(employee.role, branch);
    const std::string employee_initials = ::initials(employee.name);

    std::string app = div_<>(
        (id = "app-shell", class_ = "app-shell", data_role = employee_role),

        aside<(class_ = "shell-side")>{
            a<(class_ = "shell-brand", href = "dashboard")>(
                img<(src = "favicon.png", alt = "ILE — I Love Emas")>,
                span<>{
                    b<>{"I LOVE EMAS"},
                    span<>{"BRANCH OPERATIONS"},
                }
            ),

            div_<(class_ = "branch-switcher")>(
                span<(class_ = "branch-switcher-label")>{"ACTIVE BRANCH"},
                strong<>{active_branch},
                span<(class_ = "branch-chevron")>{"⌄"}
            ),

            nav<(class_ = "side-nav", aria_label = "Main navigation")>(
                navigation_links(page, employee.role, customer_entry_active),

                div_<(class_ = "nav-gap")>{},
                div_<(class_ = "sidebar-live role-branch-only")>{
                    span<(class_ = "live-pulse")>{},
                    span<>(strong<>{"Branch updates"}, small<>{"Live transaction recap"}),
                },

                div_<(class_ = "shell-user")>{
                    span<(class_ = "avatar")>{employee_initials},
                    span<(class_ = "who")>(b<>{employee.name}, span<>{employee_role}),
                    a<(class_ = "user-menu", href = "logout", aria_label = "Log out")>{"Logout"},
                }
            ),
        },

        div_<(class_ = "shell-main")>(
            header<(class_ = "topbar")>(
                details<(class_ = "mobile-menu")>(
                    summary<(class_ = "mobile-menu-toggle", aria_label = "Open or close navigation")>(
                        span<(class_ = "mobile-menu-icon")>{"☰"}, span<>{"Menu"}
                    ),
                    aside<(class_ = "mobile-drawer")>(
                        div_<(class_ = "mobile-drawer-branch")>(small<>{"ACTIVE BRANCH"}, strong<>{active_branch}),
                        nav<(class_ = "side-nav mobile-drawer-nav", aria_label = "Main navigation")>{
                            navigation_links(page, employee.role, customer_entry_active)
                        },
                        div_<(class_ = "shell-user mobile-drawer-user")>(
                            span<(class_ = "avatar")>{employee_initials},
                            span<(class_ = "who")>(b<>{employee.name}, span<>{employee_role}),
                            a<(class_ = "user-menu", href = "logout", aria_label = "Log out")>{"Logout"}
                        )
                    )
                ),
                div_<(class_ = "topbar-heading")>(
                    span<(class_ = "breadcrumb")>{"ILE / Operations"}, h1<>{page_title}, p<(class_ = "sub")>{subtitle}
                ),
                div_<(class_ = "spacer")>{},
                div_<(class_ = "topbar-branch")>(
                    span<(class_ = "branch-avatar")>{
                        employee.role == Role::Management ? "Management"
                        : employee.role == Role::HR       ? "HR"
                                                          : branch.name
                    },
                    span<>(strong<>{active_branch}, small<>{"Active branch"})
                )

                // TODO implement notifications
            ),
            main<(id = "page-content", class_ = "page", tabindex = "-1")>{std::move(content)}
        ),
        div_<(id = "notification-panel", class_ = "notification-panel", hidden)>{},
        div_<(id = "modal-container", aria_live = "polite")>{},
        div_<(id = "toast-host", class_ = "toast-host", aria_live = "polite")>{}
    );

    return Index(std::move(app));
}
