#include <array>

import ile;
import fmt;

int main() {
    const ile::Employee employee{"001", "Ayu Pratama", ile::Role::BranchLeader, 1};
    const ile::Branch branch{"Bandung Dago", 1, -6.89, 107.61, ""};

    fmt::println("{}", ile::html::Dashboard(employee, branch));
    fmt::println("{}", ile::html::Toast("Contoh notifikasi"));
    fmt::println("{}", ile::html::TotalTransactions(24));
    fmt::println("{}", ile::html::PurchaseSummary(14, 18500000));
    fmt::println("{}", ile::html::SaleSummary(10, 12400000));
    fmt::println("{}", ile::html::PendingTransactions(3));
    fmt::println("{}", ile::html::TransactionActivity(std::array<long long, 7>{8, 11, 6, 14, 12, 17, 24}));
    fmt::println("{}", ile::html::AttendanceSummary(8, 10, 1));
}
