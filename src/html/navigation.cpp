module;

#include <mup/html.h>

module ile;
using namespace mup::html;

auto ile::html::navigation(Page page, bool active) -> std::string {
    std::string route, icon, label;

    switch (page) {
    case Page::Dashboard:
        label = "Dashboard";
        icon  = "◈";
        route = "dashboard";
        break;
    case Page::Transactions:
        label = "Transaction History";
        icon  = "◆";
        route = "transactions";
        break;
    case Page::Queue:
        label = "Transaction Queue";
        icon  = "≋";
        route = "queue";
        break;
    case Page::Attendance:
        label = "Attendance";
        icon  = "◷";
        route = "attendance";
        break;
    case Page::Calendar:
        label = "Attendance Calendar";
        icon  = "▦";
        route = "calendar";
        break;
    case Page::Performance:
        label = "Performance";
        icon  = "↗";
        route = "performance";
        break;
    case Page::Employees:
        label = "Add Employee";
        icon  = "♙";
        route = "employees";
        break;
    case Page::Prices:
        label = "Catalog";
        icon  = "◈";
        route = "prices";
        break;
    case Page::Notifications:
        label = "Notifications";
        icon  = "♧";
        route = "notifications";
        break;
    case Page::Branches:
        label = "Branches";
        icon  = "⌂";
        route = "branches";
        break;
    case Page::Presentation:
        label = "Presentation";
        icon  = "◇";
        route = "presentation";
        break;
    }

    return a<>{
        class_       = "nav-item" + std::string(active ? " active" : ""),
        href         = route,
        aria_current = active ? "page" : "false",

        span<(class_ = "nav-icon")>{icon},
        span<(class_ = "nav-label-long")>{label},
    };
};

auto ile::html::navigation_links(Page page, Role role) -> std::string {
    return navigation_links(page, role, false);
}

auto ile::html::navigation_links(Page page, Role role, bool customer_entry_active) -> std::string {
    std::string links = p<(class_ = "nav-section-label")>{"WORKSPACE"};
    links += navigation(Page::Dashboard, page == Page::Dashboard);

    if (role == Role::BranchStaff || role == Role::BranchLeader) {
        links += a<>{
            class_       = "nav-item" + std::string(customer_entry_active ? " active" : ""),
            href         = "transactions?mode=create",
            aria_current = customer_entry_active ? "page" : "false",
            span<(class_ = "nav-icon")>{"＋"},
            span<(class_ = "nav-label-long")>{"Add Customer"},
        };
        // links += navigation(Page::Presentation, page == Page::Presentation);
    }

    links += navigation(Page::Transactions, page == Page::Transactions && !customer_entry_active);
    links += navigation(Page::Prices, page == Page::Prices);
    if (role == Role::Management || role == Role::HR)
        links += navigation(Page::Employees, page == Page::Employees);

    return links;
}
