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
        label = "Presentasi Produk";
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
