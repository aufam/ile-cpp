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
    std::string dashboard_placeholder(std::string element_id, std::string class_name);
    std::string stat_card_content(std::string label, std::string value, std::string detail, std::string icon);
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
    std::string TransactionActivity(const std::array<long long, 7> &counts);
    std::string AttendanceSummary(long long present, long long scheduled, long long late);
} // namespace ile::html
