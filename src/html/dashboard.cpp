module;

#include <algorithm>
#include <array>
#include <string>
#include <utility>

#include <mup/html.h>

module ile;
using namespace mup::html;

static auto format_idr(long long amount) -> std::string {
    const auto  digits    = std::to_string(amount);
    std::string formatted = "Rp ";
    for (std::size_t i = 0; i < digits.size(); ++i) {
        if (i > 0 && (digits.size() - i) % 3 == 0)
            formatted += '.';
        formatted += digits[i];
    }
    return formatted;
}

static auto chart_height(long long count, long long maximum) -> int {
    if (count <= 0 || maximum <= 0)
        return 0;

    const auto percent = static_cast<int>(static_cast<double>(count) * 100.0 / static_cast<double>(maximum));
    return std::min(100, std::max(10, ((percent + 9) / 10) * 10));
}

auto ile::html::stat_card_content(std::string label, std::string value, std::string detail, std::string icon) -> std::string {
    return div_<>(
        div_<(class_ = "stat-topline")>(span<(class_ = "k")>{std::move(label)}, span<(class_ = "stat-icon")>{std::move(icon)}),
        strong<(class_ = "v num")>{std::move(value)},
        span<(class_ = "trend")>{std::move(detail)}
    );
}

auto ile::html::dashboard_placeholder(std::string element_id, std::string class_name) -> std::string {
    return div_<>(id = std::move(element_id), class_ = std::move(class_name), stat_card_content("", "", "", ""));
}

auto ile::html::dashboard_panel(
    std::string title, std::string subtitle, std::string link_text, std::string route, std::string partial_id
) -> std::string {
    return section<(class_ = "card")>(
        div_<(class_ = "card-head")>(
            div_<>(h3<>{std::move(title)}, p<(class_ = "muted")>{std::move(subtitle)}),
            span<(class_ = "spacer")>{},
            a<>((href = route), std::move(link_text))
        ),
        dashboard_placeholder(std::move(partial_id), "card-body dashboard-activity-placeholder")
    );
}

auto ile::html::activity_chart_content(std::string summary, const std::array<long long, 7> &counts) -> std::string {
    static constexpr std::array<const char *, 7> labels{
        "6 days ago", "5 days ago", "4 days ago", "3 days ago", "2 days ago", "Yesterday", "Today"
    };
    const auto maximum = *std::max_element(counts.begin(), counts.end());
    long long  total   = 0;
    for (const auto count : counts)
        total += count;

    std::string bars;
    for (std::size_t i = 0; i < counts.size(); ++i) {
        bars += div_<(class_ = "chart-col")>(
            span<(class_ = "chart-item-count")>{std::to_string(counts[i])},
            span<(class_ = "chart-bar chart-bar-dynamic")>{},
            small<(class_ = "chart-item-label")>{labels[i]}
        );
        const auto marker   = "chart-bar-dynamic";
        const auto position = bars.rfind(marker);
        if (position != std::string::npos)
            bars.replace(position, std::string(marker).size(), "chart-h" + std::to_string(chart_height(counts[i], maximum)));
    }

    return div_<>(
        div_<(class_ = "mini-chart-head")>(
            strong<(class_ = "chart-total num")>{std::to_string(total)}, span<>{std::move(summary)}
        ),
        div_<(class_ = "chart-bars")>{std::move(bars)}
    );
}

static auto dashboard_shortcut(std::string title, std::string detail, std::string route, std::string icon) -> std::string {
    return a<(class_ = "dashboard-shortcut")>(
        (href = std::move(route)),
        span<(class_ = "dashboard-shortcut-icon")>{std::move(icon)},
        span<>(strong<>{std::move(title)}, small<>{std::move(detail)}),
        span<(class_ = "dashboard-shortcut-arrow")>{"→"}
    );
}

auto ile::html::Dashboard(const Employee &employee, const Branch &branch) -> std::string {
    const bool        is_management     = employee.role == Role::Management;
    const bool        has_company_scope = is_management || employee.role == Role::HR;
    const bool        is_branch_leader  = employee.role == Role::BranchLeader;
    const std::string branch_scope      = has_company_scope ? "All branches" : branch.name;
    const auto        first_name        = employee.name.substr(0, employee.name.find(' '));

    std::string heading = "Welcome back, " + first_name;
    std::string lead;
    std::string scope   = "Your transactions · " + branch_scope + " · Today";
    std::string eyebrow = "DAILY TRANSACTION RECAP";
    std::string actions;
    std::string metrics;
    std::string panels;

    if (has_company_scope) {
        eyebrow = "COMPANY OPERATIONS";
        lead    = "Review today's transactions and daily catalog updates across your branches.";
        scope   = "Company-wide transaction recap · All branches · Today";
        actions = div_<(class_ = "action-row")>(
            a<(class_ = "btn primary", href = "transactions")>{"Transaction history"},
            a<(class_ = "btn secondary", href = "prices")>{"Update catalog"}
        );
        if (is_management || employee.role == Role::HR)
            actions += a<(class_ = "btn ghost", href = "employees")>{"Add employee"};
        metrics = div_<(class_ = "grid stats-4 dashboard-stats")>(
            dashboard_placeholder("total-transactions", "stat-card dashboard-placeholder"),
            dashboard_placeholder("active-branches", "stat-card dashboard-placeholder"),
            dashboard_placeholder("purchase-summary", "stat-card dashboard-placeholder"),
            dashboard_placeholder("sale-summary", "stat-card dashboard-placeholder"),
            dashboard_placeholder("pending-transactions", "stat-card dashboard-placeholder")
        );
        panels = div_<(class_ = "grid two dashboard-main-grid")>(
            dashboard_panel(
                "Transaction activity",
                "Transactions across all branches over the last seven days",
                "View history",
                "transactions",
                "transaction-activity"
            ),
            section<(class_ = "card dashboard-workflow-card")>(
                div_<(class_ = "card-head")>(
                    div_<>(h3<>{"Daily operations"}, p<(class_ = "muted")>{"Quick links for today's work"})
                ),
                div_<(class_ = "dashboard-shortcut-list")>(
                    dashboard_shortcut("Daily catalog", "Review or update branch prices", "prices", "◇"),
                    dashboard_shortcut("Transaction history", "Review today's activity by branch", "transactions", "↗"),
                    has_company_scope ? dashboard_shortcut("Add employee", "Create a branch employee account", "employees", "+")
                                      : std::string{}
                )
            )
        );
    } else if (is_branch_leader) {
        eyebrow = "BRANCH OPERATIONS";
        lead    = "Review branch transactions, add customers, and prepare presentations.";
        scope   = branch.name + " · Branch transaction recap · Today";
        actions = div_<(class_ = "action-row")>(
            a<(class_ = "btn primary", href = "transactions?mode=create")>{"Add customer"},
            a<(class_ = "btn secondary", href = "presentation")>{"Presentation"},
            a<(class_ = "btn ghost", href = "prices")>{"Update catalog"}
        );
        metrics = div_<(class_ = "grid stats-4 dashboard-stats")>(
            dashboard_placeholder("total-transactions", "stat-card dashboard-placeholder"),
            dashboard_placeholder("purchase-summary", "stat-card dashboard-placeholder"),
            dashboard_placeholder("sale-summary", "stat-card dashboard-placeholder"),
            dashboard_placeholder("pending-transactions", "stat-card dashboard-placeholder")
        );
        panels = div_<(class_ = "grid two dashboard-main-grid")>(
            dashboard_panel(
                "Branch transaction activity",
                "Your branch's transactions over the last seven days",
                "Transaction history",
                "transactions",
                "transaction-activity"
            ),
            section<(class_ = "card dashboard-workflow-card")>(
                div_<(class_ = "card-head")>(
                    div_<>(h3<>{"Appraisal workflow"}, p<(class_ = "muted")>{"Move from customer intake to presentation"})
                ),
                div_<(class_ = "dashboard-shortcut-list")>(
                    dashboard_shortcut("Add customer", "Start a progressive appraisal", "transactions?mode=create", "+"),
                    dashboard_shortcut("Presentation", "Show appraisal results to a customer", "presentation", "◇"),
                    dashboard_shortcut("Daily catalog", "Review or update branch prices", "prices", "↗")
                )
            )
        );
    } else {
        eyebrow = "YOUR WORKSPACE";
        lead    = "Continue appraisals and review your transaction recap.";
        scope   = "Your transactions · " + branch.name + " · Today";
        actions = div_<(class_ = "action-row")>(
            a<(class_ = "btn primary", href = "transactions?mode=create")>{"Add customer"},
            a<(class_ = "btn secondary", href = "presentation")>{"Presentation"}
        );
        metrics = div_<(class_ = "grid stats-4 dashboard-stats")>(
            dashboard_placeholder("my-transactions", "stat-card dashboard-placeholder"),
            dashboard_placeholder("my-purchases", "stat-card dashboard-placeholder gold"),
            dashboard_placeholder("my-sales", "stat-card dashboard-placeholder"),
            dashboard_placeholder("my-queue", "stat-card dashboard-placeholder")
        );
        panels = div_<(class_ = "grid two dashboard-main-grid")>(
            dashboard_panel(
                "My transaction activity",
                "Your transactions over the last seven days",
                "Transaction history",
                "transactions",
                "transaction-activity"
            ),
            section<(class_ = "card dashboard-workflow-card")>(
                div_<(class_ = "card-head")>(div_<>(
                    h3<>{"Appraisal workflow"}, p<(class_ = "muted")>{"A simple path from intake to customer-ready results"}
                )),
                div_<(class_ = "dashboard-shortcut-list")>(
                    dashboard_shortcut("Add customer", "Start a progressive appraisal", "transactions?mode=create", "+"),
                    dashboard_shortcut("Presentation", "Show appraisal results to a customer", "presentation", "◇")
                )
            )
        );
    }

    const std::string role_label = employee.role == Role::Management     ? "Management"
                                   : employee.role == Role::HR           ? "HR"
                                   : employee.role == Role::BranchLeader ? "Branch Leader"
                                                                         : "Branch Staff";

    const auto content = div_<(hx_ws_connect = "ws/dashboard")>(
        div_<(class_ = "page-title-row")>(
            div_<>(
                span<(class_ = "eyebrow")>{eyebrow},
                div_<(class_ = "dashboard-heading-line")>(
                    h2<(class_ = "page-heading")>{heading},
                    span<(class_ = "badge blue dashboard-role-badge")>(span<(class_ = "dot")>{}, role_label)
                ),
                p<(class_ = "page-lead")>{lead}
            ),
            std::move(actions)
        ),

        div_<(class_ = "dashboard-scope-note")>(
            span<(class_ = "dashboard-scope-icon")>{"◈"}, span<>(strong<>{"Viewing"}, small<>{scope})
        ),

        std::move(metrics),
        std::move(panels)
    );

    return App(Page::Dashboard, employee, branch, content);
}

auto ile::html::TotalTransactions(long long count) -> std::string {
    return hx_partial<(id = "total-transactions", class_ = "stat-card dashboard-placeholder")>{
        stat_card_content("Transactions today", std::to_string(count), "all transaction types", "◆")
    };
}

auto ile::html::PurchaseSummary(long long count, long long amount) -> std::string {
    return hx_partial<(id = "purchase-summary", class_ = "stat-card dashboard-placeholder gold")>{
        stat_card_content("Purchases today", format_idr(amount), std::to_string(count) + " transactions", "↓")
    };
}

auto ile::html::SaleSummary(long long count, long long amount) -> std::string {
    return hx_partial<(id = "sale-summary", class_ = "stat-card dashboard-placeholder")>{
        stat_card_content("Sales today", format_idr(amount), std::to_string(count) + " transactions", "↑")
    };
}

auto ile::html::PendingTransactions(long long count) -> std::string {
    return hx_partial<(id = "pending-transactions", class_ = "stat-card dashboard-placeholder")>{
        stat_card_content("In progress", std::to_string(count), "transactions with items", "◷")
    };
}

auto ile::html::ActiveBranches(long long active, long long total) -> std::string {
    return hx_partial<(id = "active-branches", class_ = "stat-card dashboard-placeholder")>{
        stat_card_content("Active branches", std::to_string(active), "of " + std::to_string(total) + " branches", "⌂")
    };
}

auto ile::html::TransactionActivity(const std::array<long long, 7> &counts) -> std::string {
    return hx_partial<(id = "transaction-activity", class_ = "card-body dashboard-activity-placeholder")>{
        activity_chart_content("transactions over the last 7 days", counts)
    };
}

auto ile::html::AttendanceActivity(const std::array<long long, 7> &counts) -> std::string {
    return hx_partial<(id = "attendance-activity", class_ = "card-body dashboard-activity-placeholder")>{
        activity_chart_content("check-in dalam 7 hari", counts)
    };
}

auto ile::html::AttendanceSummary(long long present, long long scheduled, long long late) -> std::string {
    const auto not_checked_in = std::max(0LL, scheduled - present);

    return hx_partial<(id = "attendance-summary", class_ = "card-body dashboard-activity-placeholder")>{
        div_<(class_ = "attendance-summary-stats")>(
            div_<>(strong<(class_ = "attendance-present")>{std::to_string(present)}, small<>{"Hadir"}),
            div_<>(strong<(class_ = "attendance-late")>{std::to_string(late)}, small<>{"Terlambat"}),
            div_<>(strong<>{std::to_string(not_checked_in)}, small<>{"Belum hadir"})
        ),
        p<(class_ = "attendance-summary-note")>{
            std::to_string(present) + " dari " + std::to_string(scheduled) + " karyawan terjadwal sudah hadir."
        }
    };
}

auto ile::html::MyTransactions(long long count) -> std::string {
    return hx_partial<(id = "my-transactions", class_ = "stat-card dashboard-placeholder")>{
        stat_card_content("My transactions", std::to_string(count), "today", "◆")
    };
}

auto ile::html::MyPurchases(long long count, long long amount) -> std::string {
    return hx_partial<(id = "my-purchases", class_ = "stat-card dashboard-placeholder gold")>{
        stat_card_content("My purchases", format_idr(amount), std::to_string(count) + " today", "↓")
    };
}

auto ile::html::MySales(long long count, long long amount) -> std::string {
    return hx_partial<(id = "my-sales", class_ = "stat-card dashboard-placeholder")>{
        stat_card_content("My sales", format_idr(amount), std::to_string(count) + " today", "↑")
    };
}

auto ile::html::MyQueue(long long count) -> std::string {
    return hx_partial<(id = "my-queue", class_ = "stat-card dashboard-placeholder")>{
        stat_card_content("In progress", std::to_string(count), "your transactions with items", "◷")
    };
}

auto ile::html::PersonalAttendance(bool checked_in, std::string checked_in_at) -> std::string {
    return hx_partial<(id = "personal-attendance", class_ = "card-body dashboard-activity-placeholder")>{
        div_<(class_ = "personal-attendance-state")>(
            span<>(
                class_ = checked_in ? std::string("badge green") : std::string("badge amber"),
                span<(class_ = "dot")>{},
                checked_in ? "Sudah check-in" : "Belum check-in"
            ),
            strong<>{checked_in ? "Kehadiran tercatat" : "Jangan lupa check-in"},
            p<>{checked_in ? "Waktu check-in: " + checked_in_at : "Lakukan check-in sebelum memulai aktivitas."}
        )
    };
}

auto ile::html::TotalEmployees(long long count) -> std::string {
    return hx_partial<(id = "total-employees", class_ = "stat-card dashboard-placeholder")>{
        stat_card_content("Total karyawan", std::to_string(count), "di seluruh organisasi", "♙")
    };
}

auto ile::html::PresentEmployees(long long present, long long scheduled) -> std::string {
    return hx_partial<(id = "present-employees", class_ = "stat-card dashboard-placeholder")>{stat_card_content(
        "Hadir hari ini", std::to_string(present) + " / " + std::to_string(scheduled), "karyawan terjadwal", "✓"
    )};
}

auto ile::html::LateCheckIns(long long count) -> std::string {
    return hx_partial<(id = "late-checkins", class_ = "stat-card dashboard-placeholder gold")>{
        stat_card_content("Terlambat hari ini", std::to_string(count), "check-in melewati jadwal", "◷")
    };
}

auto ile::html::MissingCheckIns(long long count) -> std::string {
    return hx_partial<(id = "missing-checkins", class_ = "stat-card dashboard-placeholder")>{
        stat_card_content("Belum check-in", std::to_string(count), "karyawan terjadwal", "!")
    };
}
