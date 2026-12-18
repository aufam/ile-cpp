#include <array>
#include <cstdio>
#include <string_view>

import ile;
import fmt;

static auto render_dashboard(std::string_view page) -> bool {
    const ile::Employee staff{"018", "Raka Putra", ile::Role::BranchStaff, 1};
    const ile::Employee leader{"001", "Ayu Pratama", ile::Role::BranchLeader, 1};
    const ile::Employee management{"100", "Bima Wijaya", ile::Role::Management, 0};
    const ile::Employee hr{"200", "Nadia Putri", ile::Role::HR, 0};

    const ile::Branch branch{"Bandung Dago", 1, -6.89, 107.61, ""};
    const ile::Branch all_branches{};

    if (page == "dashboard-staff" || page == "dashboard-branch-staff") {
        fmt::println("{}", ile::html::Dashboard(staff, branch));
        fmt::println("{}", ile::html::TotalTransactions(6));
        fmt::println("{}", ile::html::PurchaseSummary(4, 4200000));
        fmt::println("{}", ile::html::SaleSummary(2, 1800000));
        fmt::println("{}", ile::html::PendingTransactions(1));
        fmt::println("{}", ile::html::TransactionActivity(std::array<long long, 7>{2, 4, 3, 5, 6, 4, 6}));
        fmt::println("{}", ile::html::AttendanceSummary(4, 5, 0));
        return true;
    }

    if (page == "dashboard-leader" || page == "dashboard-branch-leader") {
        fmt::println("{}", ile::html::Dashboard(leader, branch));
        fmt::println("{}", ile::html::TotalTransactions(24));
        fmt::println("{}", ile::html::PurchaseSummary(14, 18500000));
        fmt::println("{}", ile::html::SaleSummary(10, 12400000));
        fmt::println("{}", ile::html::PendingTransactions(3));
        fmt::println("{}", ile::html::TransactionActivity(std::array<long long, 7>{8, 11, 6, 14, 12, 17, 24}));
        fmt::println("{}", ile::html::AttendanceSummary(8, 10, 1));
        return true;
    }

    if (page == "dashboard-management") {
        fmt::println("{}", ile::html::Dashboard(management, all_branches));
        fmt::println("{}", ile::html::TotalTransactions(146));
        fmt::println("{}", ile::html::ActiveBranches(4, 5));
        fmt::println("{}", ile::html::PurchaseSummary(87, 124500000));
        fmt::println("{}", ile::html::SaleSummary(59, 98300000));
        fmt::println("{}", ile::html::PendingTransactions(12));
        fmt::println("{}", ile::html::TransactionActivity(std::array<long long, 7>{98, 112, 121, 106, 130, 138, 146}));
        fmt::println("{}", ile::html::AttendanceSummary(42, 48, 3));
        return true;
    }

    if (page == "dashboard-hr") {
        fmt::println("{}", ile::html::Dashboard(hr, all_branches));
        fmt::println("{}", ile::html::TotalEmployees(48));
        fmt::println("{}", ile::html::PresentEmployees(42, 46));
        fmt::println("{}", ile::html::LateCheckIns(3));
        fmt::println("{}", ile::html::MissingCheckIns(4));
        fmt::println("{}", ile::html::AttendanceActivity(std::array<long long, 7>{39, 41, 43, 40, 42, 38, 42}));
        fmt::println("{}", ile::html::AttendanceSummary(42, 46, 3));
        return true;
    }

    return false;
}

int main(int argc, char **argv) {
    if (argc != 2) {
        std::fprintf(stderr, "Usage: test dashboard-{staff|leader|management|hr}\n");
        return 2;
    }

    if (!render_dashboard(argv[1])) {
        std::fprintf(stderr, "Unknown dashboard role: %s\n", argv[1]);
        return 2;
    }
}
