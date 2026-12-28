module;

#include <string>
#include <string_view>
#include <array>
#include <vector>

export module ile:html;
import :domain;

namespace ile::html {
    std::string Index(std::string content);
    std::string App(Page, const Employee &, const Branch &, std::string content);
    std::string App(Page, const Employee &, const Branch &, std::string content, std::string page_title, std::string subtitle);
    std::string
    App(Page,
        const Employee &,
        const Branch &,
        std::string content,
        std::string page_title,
        std::string subtitle,
        bool        customer_entry_active);

    // Shared shell/navigation components
    std::string navigation(Page, bool active);
    std::string navigation_links(Page page, Role role);
    std::string navigation_links(Page page, Role role, bool customer_entry_active);

    // Shared form components
    std::string form_hidden(std::string field_name, std::string field_value);
    std::string form_field(std::string label, std::string control);

    // Shared transaction components
    std::string transaction_status_badge(TransactionStatus status);

    // Dashboard components
    std::string dashboard_placeholder(std::string element_id, std::string class_name);
    std::string stat_card_content(std::string label, std::string value, std::string detail, std::string icon);
    std::string
    dashboard_panel(std::string title, std::string subtitle, std::string link_text, std::string route, std::string partial_id);
    std::string activity_chart_content(std::string summary, const std::array<long long, 7> &counts);
} // namespace ile::html

/// Login page.
export namespace ile::html {
    std::string Login();
} // namespace ile::html

/// Dashboard page and its role-specific partial renderers.
export namespace ile::html {
    std::string Dashboard(const Employee &, const Branch &);

    // Shared dashboard metrics
    std::string TotalTransactions(long long count);
    std::string PurchaseSummary(long long count, long long amount);
    std::string SaleSummary(long long count, long long amount);
    std::string PendingTransactions(long long count);
    std::string ActiveBranches(long long active, long long total);
    std::string TransactionActivity(const std::array<long long, 7> &counts);
    std::string AttendanceSummary(long long present, long long scheduled, long long late);

    // Branch Staff dashboard metrics
    std::string MyTransactions(long long count);
    std::string MyPurchases(long long count, long long amount);
    std::string MySales(long long count, long long amount);
    std::string MyQueue(long long count);
    std::string PersonalAttendance(bool checked_in, std::string checked_in_at);

    // HR dashboard metrics
    std::string TotalEmployees(long long count);
    std::string PresentEmployees(long long present, long long scheduled);
    std::string LateCheckIns(long long count);
    std::string MissingCheckIns(long long count);
    std::string AttendanceActivity(const std::array<long long, 7> &counts);
} // namespace ile::html

/// Live camera attendance check-in and check-out page.
export namespace ile::html {
    std::string Attendance(const Employee &, const Branch &, std::string_view mode);
} // namespace ile::html

/// Employee administration and a short audit trail.
export namespace ile::html {
    std::string EmployeeManagement(const Employee &, const Branch &, const EmployeeAdminData &, long long branch_filter_id);
    std::string EmployeeManagementPartial(
        const Employee &, const Branch &, const EmployeeAdminData &, long long branch_filter_id, std::string_view message
    );
} // namespace ile::html

/// Transaction list and resumable appraisal workflow pages.
export namespace ile::html {
    std::string AddCustomer(const Employee &, const Branch &);
    std::string Transactions(
        const Employee &,
        const Branch &,
        const std::vector<TransactionListItem> &,
        const TransactionFilters &,
        const std::vector<PriceBranch> &
    );
    std::string TransactionHistoryPartial(const Employee &, const std::vector<TransactionListItem> &);
    std::string TransactionDetail(const Employee &, const Branch &, const TransactionRecord &, const std::vector<CatalogItem> &);
    std::string TransactionDetail(
        const Employee &, const Branch &, const TransactionRecord &, const std::vector<CatalogItem> &, std::string_view step
    );
    std::string TransactionDetailPartial(
        const Employee &, const Branch &, const TransactionRecord &, const std::vector<CatalogItem> &
    );
    std::string TransactionDetailPartial(
        const Employee &, const Branch &, const TransactionRecord &, const std::vector<CatalogItem> &, std::string_view step
    );
} // namespace ile::html

/// Branch-scoped catalog prices with role-aware editing controls.
export namespace ile::html {
    std::string Prices(const Employee &, const Branch &, const std::vector<PriceBranch> &, const BranchPriceList &);
} // namespace ile::html

/// Presentation selector and customer-facing results page.
export namespace ile::html {
    std::string Presentation(const Employee &, const Branch &, const std::vector<TransactionListItem> &);
    std::string CustomerPresentation(const TransactionRecord &);
} // namespace ile::html

/// Shared notification partial used to report form results.
export namespace ile::html {
    std::string Toast(std::string content);
} // namespace ile::html
