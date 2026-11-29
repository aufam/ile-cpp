#include <mup/html.h>

std::string NavigationItem(std::string label, std::string icon, std::string route, bool active);

std::string BottomNavigation(std::string currentPage) {
    using namespace mup::html;

    return nav<(class_ = "mobile-nav", aria_label = "Navigasi mobile")>(
        NavigationItem("Ringkasan", "◈", "demo/dashboard", currentPage == "dashboard"),
        NavigationItem("Transaksi", "◆", "demo/transactions", currentPage == "transactions"),
        NavigationItem("Absensi", "◷", "demo/attendance", currentPage == "attendance"),
        NavigationItem("Kinerja", "↗", "demo/performance", currentPage == "performance"),
        NavigationItem(
            "Lainnya",
            "•••",
            "demo/employees",
            currentPage != "dashboard" && currentPage != "transactions" && currentPage != "attendance" &&
                currentPage != "performance"
        )
    );
}
