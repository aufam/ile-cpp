module;

#include <boost/asio.hpp>
#include <queue>

export module ile:repository;
import :domain;
import cpx.sqlite;

namespace ile {
    struct ConnectionPool {
        ConnectionPool(const std::string &filepath, size_t n);

        struct Releaser {
            ConnectionPool           &pool;
            cpx::sqlite3::Connection &conn;

            void operator()();
        };

        boost::asio::awaitable<std::pair<cpx::sqlite3::Connection &, Releaser>> acquire();

        std::vector<std::unique_ptr<cpx::sqlite3::Connection>> conns;
        std::queue<cpx::sqlite3::Connection *>                 available;
        std::vector<std::weak_ptr<boost::asio::steady_timer>>  waiters;
        std::mutex                                             mtx;
    };
} // namespace ile

export namespace ile {
    struct Repository {
        using Connection = cpx::sqlite3::Connection;

        ConnectionPool reader;
        ConnectionPool writer;

        Repository(const std::string &filepath, size_t n)
            : reader(filepath, n)
            , writer(filepath, 1) {}

        // Dashboard query result
        struct DashboardData {
            long long                transactions_today         = 0;
            long long                purchases_today            = 0;
            long long                purchase_total_today       = 0;
            long long                sales_today                = 0;
            long long                sale_total_today           = 0;
            long long                pending_transactions_today = 0;
            long long                active_branches            = 0;
            long long                total_branches             = 0;
            long long                total_employees            = 0;
            long long                scheduled_employees        = 0;
            long long                present_employees          = 0;
            long long                late_checkins              = 0;
            long long                missing_checkins           = 0;
            std::array<long long, 7> transaction_activity{};
            std::array<long long, 7> attendance_activity{};
            bool                     employee_checked_in = false;
            std::string              employee_check_in_time;
        };

        // Authentication/session
        boost::asio::awaitable<std::string> login(std::string_view employee_identity, std::string_view password);
        boost::asio::awaitable<void>        logout(std::string_view session_id);
        boost::asio::awaitable<Employee>    get_employee(std::string_view session_id);
        boost::asio::awaitable<Page>        get_last_page(std::string_view session_id);

        // Employee/branch lookup
        boost::asio::awaitable<Employee> get_employee_by_nik(std::string_view nik);
        boost::asio::awaitable<Branch>   get_branch(long long branch_id);

        // Employee management page (Management and HR).
        boost::asio::awaitable<EmployeeAdminData> get_employee_admin_data(const Employee &actor);
        boost::asio::awaitable<void>              add_employee(
            const Employee  &actor,
            std::string_view nik,
            std::string_view name,
            std::string_view password,
            Role             role,
            long long        branch_id,
            long long        salary
        );
        boost::asio::awaitable<void>
        change_employee_role(const Employee &actor, long long employee_id, Role role, long long branch_id);
        boost::asio::awaitable<void> remove_employee(const Employee &actor, long long employee_id);
        boost::asio::awaitable<void> restore_employee(const Employee &actor, long long employee_id);

        // Dashboard page
        boost::asio::awaitable<DashboardData> get_dashboard_data(const Employee &employee);

        // Prices page
        /// Management and HR see every branch; branch employees are scoped to their assigned branch.
        boost::asio::awaitable<std::vector<PriceBranch>> get_price_branches(const Employee &employee);
        /// Loads the latest effective price list, enforcing branch visibility.
        boost::asio::awaitable<BranchPriceList>          get_branch_price_list(const Employee &employee, long long branch_id);
        /// Publishes an immutable branch-specific price-list revision.
        boost::asio::awaitable<void>
        publish_branch_prices(const Employee &employee, long long branch_id, const std::vector<PriceUpdate> &updates);

        // Transactions page data
        boost::asio::awaitable<std::vector<CatalogItem>> get_catalog_items();

        /// Returns today's transactions within the employee's scope; Management and HR see all branches.
        boost::asio::awaitable<std::vector<TransactionListItem>> get_transactions(const Employee &employee);
        /// Returns filtered history, defaulting to today's transactions when no dates are supplied.
        boost::asio::awaitable<std::vector<TransactionListItem>>
        get_transactions(const Employee &employee, const TransactionFilters &filters);

        /// Loads a transaction only when the employee can view its branch.
        boost::asio::awaitable<TransactionRecord> get_transaction(const Employee &employee, long long transaction_id);

        // Shared draft/appraisal workflow (Branch Staff and Branch Leader).
        /// Creates a draft assigned to the employee's branch.
        boost::asio::awaitable<long long> create_transaction_draft(
            const Employee  &employee,
            std::string_view customer_identifier,
            std::string_view customer_name,
            std::string_view customer_source,
            TransactionType  type
        );

        /// Updates customer details while the transaction remains editable.
        boost::asio::awaitable<void> update_transaction_customer(
            const Employee  &employee,
            long long        transaction_id,
            std::string_view customer_identifier,
            std::string_view customer_name,
            std::string_view customer_source,
            TransactionType  type
        );

        /// Adds an unmeasured item linked to today's latest branch price list; throws if today's price is not set.
        boost::asio::awaitable<long long> add_transaction_item(const Employee &employee, long long transaction_id);

        /// Adds a measured item priced from today's latest branch price list.
        boost::asio::awaitable<long long> add_transaction_item(
            const Employee  &employee,
            long long        transaction_id,
            long long        item_id,
            long long        weight_mg,
            double           purity,
            ItemCondition    condition,
            long long        adjustment,
            std::string_view appraisal_notes
        );

        /// Updates item selection, measurements, and recalculates subtotal from today's latest branch price list.
        boost::asio::awaitable<void> update_transaction_item(
            const Employee  &employee,
            long long        transaction_id,
            long long        transaction_item_id,
            long long        item_id,
            long long        weight_mg,
            double           purity,
            ItemCondition    condition,
            long long        adjustment,
            std::string_view appraisal_notes
        );

        /// Removes a line item from an editable transaction and refreshes its total.
        boost::asio::awaitable<void>
        remove_transaction_item(const Employee &employee, long long transaction_id, long long item_id);

        /// Advances or returns a draft between measurement and review.
        boost::asio::awaitable<void> advance_transaction_to_review(const Employee &employee, long long transaction_id);
        boost::asio::awaitable<void> return_transaction_to_measurements(const Employee &employee, long long transaction_id);

        /// Submits a reviewed draft.
        boost::asio::awaitable<void> submit_transaction(const Employee &employee, long long transaction_id);

        /// Records the full remaining balance and marks the transaction complete when settled.
        boost::asio::awaitable<void>
        record_transaction_payment(const Employee &employee, long long transaction_id, PaymentMethod method, long long amount);

        /// Cancels an unpaid draft or pending transaction.
        boost::asio::awaitable<void> cancel_transaction(const Employee &employee, long long transaction_id);

        /// Replaces the selected photo field on one line item.
        boost::asio::awaitable<void> update_transaction_photo(
            const Employee      &employee,
            long long            transaction_id,
            long long            transaction_item_id,
            MeasurementPhotoKind kind,
            std::string_view     image_path
        );

        /// Returns submitted/completed transactions for the Presentation page, including earlier dates.
        boost::asio::awaitable<std::vector<TransactionListItem>> get_presentable_transactions(const Employee &employee);
    };
} // namespace ile
