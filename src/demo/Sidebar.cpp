#include <mup/html.h>

#include <string>

std::string NavigationItem(std::string label, std::string icon, std::string route, bool active);

std::string Sidebar(std::string currentPage, std::string currentRole) {
    using namespace mup::html;

    return aside<(class_ = "shell-side")>(
        a<(class_ = "shell-brand", href = "?view=dashboard")>(
            img<(src = "favicon.png", alt = "ILE — I Love Emas")>,
            span<>(
                b<>{"I LOVE EMAS"},
                span<>{"OPERASIONAL CABANG"}
            )
        ),
        div_<(class_ = "branch-switcher")>(
            span<(class_ = "branch-switcher-label")>{"CABANG AKTIF"},
            strong<>(currentRole == "Management" ? "Seluruh cabang" : "Bandung • Dago"),
            span<(class_ = "branch-chevron")>{"⌄"}
        ),
        nav<(class_ = "side-nav", aria_label = "Navigasi utama")>(
            p<(class_ = "nav-section-label")>{"MENU UTAMA"},
            NavigationItem("Ringkasan", "◈", "demo/dashboard", currentPage == "dashboard"),
            NavigationItem("Transaksi", "◆", "demo/transactions", currentPage == "transactions"),
            NavigationItem("Antrian Transaksi", "≋", "demo/queue", currentPage == "queue"),
            p<(class_ = "nav-section-label nav-section-spaced")>{"TIM & OPERASIONAL"},
            NavigationItem("Absensi", "◷", "demo/attendance", currentPage == "attendance"),
            NavigationItem("Kalender Absensi", "▦", "demo/attendance/calendar", currentPage == "calendar"),
            NavigationItem("Absensi Wajah", "◎", "demo/attendance/face", currentPage == "face"),
            NavigationItem("Kinerja", "↗", "demo/performance", currentPage == "performance"),
            NavigationItem("Karyawan", "♙", "demo/employees", currentPage == "employees"),
            NavigationItem("Cabang", "⌂", "demo/branches", currentPage == "branches"),
            NavigationItem("Harga Produk", "◈", "demo/prices", currentPage == "prices"),
            NavigationItem("Presentasi Produk", "◇", "demo/presentation", currentPage == "presentation"),
            NavigationItem("Notifikasi", "♧", "demo/notifications", currentPage == "notifications"),
            div_<(class_ = "nav-gap")>{},
            div_<(class_ = "sidebar-live")>(
                span<(class_ = "live-pulse")>{},
                span<>(
                    strong<>{"Pola sinkronisasi demo"},
                    small<>{"Pratinjau lintas perangkat"}
                )
            ),
            div_<(class_ = "shell-user")>(
                span<(id = "active-user-avatar", class_ = "avatar")>(
                    currentRole == "Management" ? "MP" : currentRole == "Branch Leader" ? "BS" : "RA"
                ),
                span<(class_ = "who")>(
                    b<(id = "active-user-name")>(
                        currentRole == "Management" ? "Mira Pratama" :
                        currentRole == "Branch Leader" ? "Budi Santoso" : "Rani Amelia"
                    ),
                    span<(id = "active-user-role")>{currentRole}
                ),
                button<(class_ = "user-menu", type = "button", hx_post = "demo/auth/logout", hx_target = "body", hx_swap = "innerHTML", aria_label = "Keluar dari akun demo")>{"⋯"}
            )
        )
    );
}
