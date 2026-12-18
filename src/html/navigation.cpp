module;

#include <mup/html.h>

module ile;
using namespace mup::html;

auto ile::html::navigation(Page page, bool active) -> std::string {
    std::string route, icon, label;

    switch (page) {
    case Page::Dashboard:
        label = "Ringkasan";
        icon  = "◈";
        route = "dashboard";
        break;
    case Page::Transactions:
        label = "Transaksi";
        icon  = "◆";
        route = "transactions";
        break;
    case Page::Queue:
        label = "Antrian Transaksi";
        icon  = "≋";
        route = "queue";
        break;
    case Page::Attendance:
        label = "Absensi";
        icon  = "◷";
        route = "attendance";
        break;
    case Page::Calendar:
        label = "Kalender Absensi";
        icon  = "▦";
        route = "calendar";
        break;
    case Page::Performance:
        label = "Kinerja";
        icon  = "↗";
        route = "performance";
        break;
    case Page::Employees:
        label = "Karyawan";
        icon  = "♙";
        route = "employees";
        break;
    case Page::Prices:
        label = "Harga Produk";
        icon  = "◈";
        route = "prices";
        break;
    case Page::Notifications:
        label = "Notifikasi";
        icon  = "♧";
        route = "notifications";
        break;
    case Page::Branches:
        label = "Cabang";
        icon  = "⌂";
        route = "branches";
        break;
    case Page::Presentation:
        label = "Presentasi Hasil";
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
    std::string links = p<(class_ = "nav-section-label")>{"MENU UTAMA"};
    links += navigation(Page::Dashboard, page == Page::Dashboard);
    if (role != Role::HR)
        links += navigation(Page::Transactions, page == Page::Transactions);
    if (role == Role::BranchStaff || role == Role::BranchLeader)
        links += navigation(Page::Queue, page == Page::Queue);
    links += navigation(Page::Attendance, page == Page::Attendance);
    links += navigation(Page::Calendar, page == Page::Calendar);
    links += navigation(Page::Performance, page == Page::Performance);
    links += navigation(Page::Employees, page == Page::Employees);
    links += navigation(Page::Prices, page == Page::Prices);
    links += navigation(Page::Notifications, page == Page::Notifications);

    if (role != Role::BranchStaff)
        links += navigation(Page::Branches, page == Page::Branches);
    if (role != Role::Management && role != Role::HR)
        links += navigation(Page::Presentation, page == Page::Presentation);

    return links;
}
