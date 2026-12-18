module;

#include <string>
#include <array>

export module ile:html;
import :domain;

namespace ile::html {
    std::string Index(std::string content);
    std::string App(Page, const Employee &, const Branch &, std::string content);

    // components
    std::string navigation(Page, bool active);
    std::string navigation_links(Page page, Role role);
    std::string dashboard_placeholder(std::string element_id, std::string class_name);
    std::string stat_card_content(std::string label, std::string value, std::string detail, std::string icon);
    std::string dashboard_panel(
        std::string title, std::string subtitle, std::string link_text, std::string route, std::string partial_id
    );
    std::string activity_chart_content(std::string summary, const std::array<long long, 7> &counts);
} // namespace ile::html

// pages
export namespace ile::html {
    std::string Login();
    std::string Dashboard(const Employee &, const Branch &);
} // namespace ile::html

// hx partial
export namespace ile::html {
    std::string Toast(std::string content);
    std::string TotalTransactions(long long count);
    std::string PurchaseSummary(long long count, long long amount);
    std::string SaleSummary(long long count, long long amount);
    std::string PendingTransactions(long long count);
    std::string ActiveBranches(long long active, long long total);
    std::string TransactionActivity(const std::array<long long, 7> &counts);
    std::string AttendanceSummary(long long present, long long scheduled, long long late);
    std::string MyTransactions(long long count);
    std::string MyPurchases(long long count, long long amount);
    std::string MySales(long long count, long long amount);
    std::string MyQueue(long long count);
    std::string PersonalAttendance(bool checked_in, std::string checked_in_at);
    std::string TotalEmployees(long long count);
    std::string PresentEmployees(long long present, long long scheduled);
    std::string LateCheckIns(long long count);
    std::string MissingCheckIns(long long count);
    std::string AttendanceActivity(const std::array<long long, 7> &counts);
} // namespace ile::html
