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
        return "Seluruh cabang";

    return branch.name;
}

static auto initials(const std::string &name) -> std::string {
    const auto first = name.find_first_not_of(' ');
    if (first == std::string::npos)
        return "?";

    const auto last = name.find_last_not_of(' ');
    const auto separator = name.find(' ', first);
    if (separator == std::string::npos || separator > last)
        return name.substr(first, 1);

    return name.substr(first, 1) + name.substr(last, 1);
}

static auto page_copy(ile::Page page, std::string &title, std::string &subtitle) -> void {
    switch (page) {
    case ile::Page::Dashboard:
        title = "Ringkasan";
        subtitle = "Pantau aktivitas dan kondisi operasional hari ini.";
        break;
    case ile::Page::Transactions:
        title = "Transaksi";
        subtitle = "Kelola pembelian dan penjualan di cabang.";
        break;
    case ile::Page::Queue:
        title = "Antrian Transaksi";
        subtitle = "Pantau transaksi yang menunggu dan sedang diproses.";
        break;
    case ile::Page::Attendance:
        title = "Absensi";
        subtitle = "Tinjau kehadiran karyawan.";
        break;
    case ile::Page::Calendar:
        title = "Kalender Absensi";
        subtitle = "Lihat jadwal dan riwayat kehadiran.";
        break;
    case ile::Page::Performance:
        title = "Kinerja";
        subtitle = "Pantau pencapaian karyawan dan cabang.";
        break;
    case ile::Page::Employees:
        title = "Karyawan";
        subtitle = "Kelola informasi dan akses karyawan.";
        break;
    case ile::Page::Prices:
        title = "Harga Produk";
        subtitle = "Lihat harga produk yang berlaku di cabang.";
        break;
    case ile::Page::Notifications:
        title = "Notifikasi";
        subtitle = "Pembaruan penting untuk operasional.";
        break;
    case ile::Page::Branches:
        title = "Cabang";
        subtitle = "Ringkasan dan pengelolaan cabang.";
        break;
    case ile::Page::Presentation:
        title = "Presentasi Produk";
        subtitle = "Tampilkan informasi produk kepada pelanggan.";
        break;
    }
}

auto ile::html::App(Page page, const Employee &employee, const Branch &branch, std::string content) -> std::string {
    const std::string employee_role = ::role_name(employee.role);
    const std::string active_branch = ::branch_name(employee.role, branch);
    const std::string employee_initials = ::initials(employee.name);

    std::string page_title, subtitle;
    page_copy(page, page_title, subtitle);

    std::string app = div_<>(
        (id = "app-shell", class_ = "app-shell", data_role = employee_role),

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
                strong<>{active_branch},
                span<(class_ = "branch-chevron")>{"⌄"}
            ),

            nav<(class_ = "side-nav", aria_label = "Navigasi utama")>(
                p<(class_ = "nav-section-label")>{"MENU UTAMA"},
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
                    employee.role != Role::Management && employee.role != Role::HR,
                    [&]() { return navigation(Page::Presentation, page == Page::Presentation); }
                ),

                div_<(class_ = "nav-gap")>{},
                div_<(class_ = "sidebar-live role-branch-only")>{
                    span<(class_ = "live-pulse")>{},
                    span<>(strong<>{"Sinkronisasi cabang"}, small<>{"Pola WebSocket demo"}),
                },

                div_<(class_ = "shell-user")>{
                    span<(class_ = "avatar")>{employee_initials},
                    span<(class_ = "who")>(b<>{employee.name}, span<>{employee_role}),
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
                    span<>(strong<>{active_branch}, small<>{"Cabang aktif"})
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
