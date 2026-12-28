#include <boost/asio.hpp>

import ile;
import fmt;

// Fill dashboard placeholders with their live partials so test output is a usable static preview.
static auto inject_dashboard_partial(std::string &page, std::string_view id, std::string_view partial) -> void {
    const auto partial_content_start = partial.find('>');
    const auto partial_content_end   = partial.rfind("</hx-partial>");
    const auto id_position           = page.find("id=\"" + std::string(id) + "\"");
    if (partial_content_start == std::string_view::npos || partial_content_end == std::string_view::npos ||
        id_position == std::string::npos)
        throw std::runtime_error("dashboard preview could not locate its partial placeholder");

    const auto opening_tag_end = page.find('>', id_position);
    if (opening_tag_end == std::string::npos)
        throw std::runtime_error("dashboard preview contains an incomplete placeholder");

    std::size_t depth  = 1;
    auto        cursor = opening_tag_end + 1;
    while (depth > 0) {
        const auto next_open  = page.find("<div", cursor);
        const auto next_close = page.find("</div>", cursor);
        if (next_close == std::string::npos)
            throw std::runtime_error("dashboard preview contains an unclosed placeholder");
        if (next_open != std::string::npos && next_open < next_close) {
            ++depth;
            cursor = next_open + 4;
            continue;
        }

        --depth;
        if (depth == 0) {
            page.replace(
                opening_tag_end + 1,
                next_close - opening_tag_end - 1,
                partial.data() + partial_content_start + 1,
                partial_content_end - partial_content_start - 1
            );
            return;
        }
        cursor = next_close + 6;
    }
}

static auto render_dashboard(ile::Repository &repo, std::string_view page) -> boost::asio::awaitable<bool> {
    std::string_view nik;
    if (page == "dashboard-staff" || page == "dashboard-branch-staff")
        nik = "001";
    else if (page == "dashboard-leader" || page == "dashboard-branch-leader")
        nik = "002";
    else if (page == "dashboard-management")
        nik = "003";
    else if (page == "dashboard-hr")
        nik = "004";
    else
        co_return false;

    const auto  employee = co_await repo.get_employee_by_nik(nik);
    ile::Branch branch;
    if (employee.branch_id != 0)
        branch = co_await repo.get_branch(employee.branch_id);
    const auto data = co_await repo.get_dashboard_data(employee);

    auto dashboard = ile::html::Dashboard(employee, branch);
    switch (employee.role) {
    case ile::Role::BranchStaff:
        inject_dashboard_partial(dashboard, "my-transactions", ile::html::MyTransactions(data.transactions_today));
        inject_dashboard_partial(
            dashboard, "my-purchases", ile::html::MyPurchases(data.purchases_today, data.purchase_total_today)
        );
        inject_dashboard_partial(dashboard, "my-sales", ile::html::MySales(data.sales_today, data.sale_total_today));
        inject_dashboard_partial(dashboard, "my-queue", ile::html::MyQueue(data.pending_transactions_today));
        inject_dashboard_partial(dashboard, "transaction-activity", ile::html::TransactionActivity(data.transaction_activity));
        break;
    case ile::Role::BranchLeader:
        inject_dashboard_partial(dashboard, "total-transactions", ile::html::TotalTransactions(data.transactions_today));
        inject_dashboard_partial(
            dashboard, "purchase-summary", ile::html::PurchaseSummary(data.purchases_today, data.purchase_total_today)
        );
        inject_dashboard_partial(dashboard, "sale-summary", ile::html::SaleSummary(data.sales_today, data.sale_total_today));
        inject_dashboard_partial(
            dashboard, "pending-transactions", ile::html::PendingTransactions(data.pending_transactions_today)
        );
        inject_dashboard_partial(dashboard, "transaction-activity", ile::html::TransactionActivity(data.transaction_activity));
        break;
    case ile::Role::Management:
    case ile::Role::HR:
        inject_dashboard_partial(dashboard, "total-transactions", ile::html::TotalTransactions(data.transactions_today));
        inject_dashboard_partial(
            dashboard, "active-branches", ile::html::ActiveBranches(data.active_branches, data.total_branches)
        );
        inject_dashboard_partial(
            dashboard, "purchase-summary", ile::html::PurchaseSummary(data.purchases_today, data.purchase_total_today)
        );
        inject_dashboard_partial(dashboard, "sale-summary", ile::html::SaleSummary(data.sales_today, data.sale_total_today));
        inject_dashboard_partial(
            dashboard, "pending-transactions", ile::html::PendingTransactions(data.pending_transactions_today)
        );
        inject_dashboard_partial(dashboard, "transaction-activity", ile::html::TransactionActivity(data.transaction_activity));
        break;
    }
    fmt::println("{}", dashboard);

    co_return true;
}

static auto render_transaction_page(ile::Repository &repo, std::string_view page) -> boost::asio::awaitable<bool> {
    if (page == "add-customer") {
        const auto employee = co_await repo.get_employee_by_nik("001");
        const auto branch   = co_await repo.get_branch(employee.branch_id);
        fmt::println("{}", ile::html::AddCustomer(employee, branch));
        co_return true;
    }

    if (page == "transactions-hr") {
        const auto        employee     = co_await repo.get_employee_by_nik("004");
        const auto        transactions = co_await repo.get_transactions(employee);
        const auto        branches     = co_await repo.get_price_branches(employee);
        const ile::Branch branch{};
        fmt::println("{}", ile::html::Transactions(employee, branch, transactions, ile::TransactionFilters{}, branches));
        co_return true;
    }
    if (page == "transactions-management") {
        const auto        employee     = co_await repo.get_employee_by_nik("003");
        const auto        transactions = co_await repo.get_transactions(employee);
        const auto        branches     = co_await repo.get_price_branches(employee);
        const ile::Branch branch{};
        fmt::println("{}", ile::html::Transactions(employee, branch, transactions, ile::TransactionFilters{}, branches));
        co_return true;
    }

    const auto employee = co_await repo.get_employee_by_nik("001");
    const auto branch   = co_await repo.get_branch(employee.branch_id);

    if (page == "transactions-filter") {
        ile::TransactionFilters filters;
        filters.date_from       = "2000-01-01";
        filters.date_to         = "2099-12-31";
        filters.appraiser       = "Lisa";
        filters.customer_name   = "Maya";
        filters.item_name       = "Gold";
        filters.type            = 0;
        const auto transactions = co_await repo.get_transactions(employee, filters);
        fmt::println("{}", ile::html::TransactionHistoryPartial(employee, transactions));
        co_return true;
    }

    if (page == "transactions") {
        const auto transactions = co_await repo.get_transactions(employee);
        const auto branches     = co_await repo.get_price_branches(employee);
        fmt::println("{}", ile::html::Transactions(employee, branch, transactions, ile::TransactionFilters{}, branches));
        co_return true;
    }

    if (page == "transaction-detail" || page == "transaction-detail-customer" ||
        page == "transaction-detail-review" || page == "transaction-detail-payment") {
        const auto transactions = co_await repo.get_transactions(employee);
        if (transactions.empty())
            co_return false;
        const auto transaction = co_await repo.get_transaction(employee, transactions.front().id);
        const auto catalog     = co_await repo.get_catalog_items();
        const std::string_view step =
            page == "transaction-detail-review"    ? "review"
            : page == "transaction-detail-payment" ? "payment"
                                                   : "customer";
        fmt::println("{}", ile::html::TransactionDetail(employee, branch, transaction, catalog, step));
        co_return true;
    }

    if (page == "presentation") {
        const auto transactions = co_await repo.get_presentable_transactions(employee);
        fmt::println("{}", ile::html::Presentation(employee, branch, transactions));
        co_return true;
    }

    if (page == "customer-presentation") {
        const auto transactions = co_await repo.get_presentable_transactions(employee);
        if (transactions.empty())
            co_return false;
        const auto transaction = co_await repo.get_transaction(employee, transactions.front().id);
        fmt::println("{}", ile::html::CustomerPresentation(transaction));
        co_return true;
    }

    co_return false;
}

static auto render_employee_management(ile::Repository &repo, std::string_view page) -> boost::asio::awaitable<bool> {
    std::string_view nik;
    if (page == "employees-management")
        nik = "003";
    else if (page == "employees-hr")
        nik = "004";
    else if (page == "employees-head-office")
        nik = "003";
    else
        co_return false;

    const auto employee        = co_await repo.get_employee_by_nik(nik);
    const auto data            = co_await repo.get_employee_admin_data(employee);
    const auto selected_branch = page == "employees-head-office" || data.branches.empty() ? 0LL : data.branches.front().id;
    fmt::println("{}", ile::html::EmployeeManagement(employee, ile::Branch{}, data, selected_branch));
    co_return true;
}

static auto exercise_employee_workflow(ile::Repository &repo) -> boost::asio::awaitable<bool> {
    const auto manager  = co_await repo.get_employee_by_nik("003");
    const auto branches = co_await repo.get_price_branches(manager);
    if (branches.empty())
        throw std::runtime_error("the employee workflow needs at least one branch");

    const auto employee_count = (co_await repo.get_employee_admin_data(manager)).employees.size();
    const auto test_nik       = "SMOKE-" + std::to_string(employee_count);
    co_await repo.add_employee(
        manager, test_nik, "Employee Workflow Test", "temporary-password", ile::Role::BranchStaff, branches.front().id, 0
    );

    auto      data            = co_await repo.get_employee_admin_data(manager);
    long long new_employee_id = 0;
    for (const auto &employee : data.employees)
        if (employee.nik == test_nik)
            new_employee_id = employee.id;
    if (new_employee_id <= 0)
        throw std::runtime_error("new employee was not added to the employee list");

    co_await repo.change_employee_role(manager, new_employee_id, ile::Role::HR, 0);
    co_await repo.remove_employee(manager, new_employee_id);
    data                = co_await repo.get_employee_admin_data(manager);
    bool inactive_found = false;
    for (const auto &employee : data.employees)
        inactive_found |= employee.id == new_employee_id && !employee.active && employee.role == ile::Role::HR;
    if (!inactive_found)
        throw std::runtime_error("employee removal did not deactivate the account");

    co_await repo.restore_employee(manager, new_employee_id);
    data              = co_await repo.get_employee_admin_data(manager);
    bool active_found = false;
    for (const auto &employee : data.employees)
        active_found |= employee.id == new_employee_id && employee.active;
    if (!active_found || data.recent_changes.size() < 4)
        throw std::runtime_error("employee reactivation or change history did not persist");

    co_return true;
}

static auto render_prices_page(ile::Repository &repo, std::string_view page) -> boost::asio::awaitable<bool> {
    std::string_view nik;
    if (page == "prices-staff")
        nik = "001";
    else if (page == "prices-leader")
        nik = "002";
    else if (page == "prices-management")
        nik = "003";
    else if (page == "prices-hr")
        nik = "004";
    else
        co_return false;

    const auto employee = co_await repo.get_employee_by_nik(nik);
    const auto branches = co_await repo.get_price_branches(employee);
    if (branches.empty())
        co_return false;

    const auto selected_branch =
        employee.role == ile::Role::Management || employee.role == ile::Role::HR ? branches.front().id : employee.branch_id;
    const auto  price_list = co_await repo.get_branch_price_list(employee, selected_branch);
    ile::Branch branch;
    if (employee.branch_id != 0)
        branch = co_await repo.get_branch(employee.branch_id);

    fmt::println("{}", ile::html::Prices(employee, branch, branches, price_list));
    co_return true;
}

static auto render_attendance_page(ile::Repository &repo, std::string_view page) -> boost::asio::awaitable<bool> {
    std::string_view mode;
    if (page == "attendance-checkin")
        mode = "checkin";
    else if (page == "attendance-checkout")
        mode = "checkout";
    else
        co_return false;

    const auto employee = co_await repo.get_employee_by_nik("001");
    const auto branch   = co_await repo.get_branch(employee.branch_id);
    fmt::println("{}", ile::html::Attendance(employee, branch, mode));
    co_return true;
}

static auto exercise_price_workflow(ile::Repository &repo) -> boost::asio::awaitable<bool> {
    const auto manager  = co_await repo.get_employee_by_nik("003");
    const auto leader   = co_await repo.get_employee_by_nik("002");
    const auto branches = co_await repo.get_price_branches(manager);
    if (branches.empty())
        throw std::runtime_error("the price workflow needs at least one branch");

    const auto branch_id = leader.branch_id;
    if (branch_id <= 0)
        throw std::runtime_error("the branch leader is not assigned to a branch");
    auto current = co_await repo.get_branch_price_list(leader, branch_id);
    if (current.items.empty())
        throw std::runtime_error("the price workflow needs seeded catalog prices");

    const auto                          item_id        = current.items.front().item_id;
    auto                                price          = current.items.front().price;
    const std::vector<ile::PriceUpdate> leader_updates = {
        {item_id, price + 10}
    };
    co_await repo.publish_branch_prices(leader, branch_id, leader_updates);
    current = co_await repo.get_branch_price_list(leader, branch_id);
    if (current.items.empty() || current.items.front().price != price + 10)
        throw std::runtime_error("the branch leader price update was not published");

    price                                               = current.items.front().price;
    const std::vector<ile::PriceUpdate> manager_updates = {
        {item_id, price + 10}
    };
    co_await repo.publish_branch_prices(manager, branch_id, manager_updates);
    const auto manager_update = co_await repo.get_branch_price_list(manager, branch_id);
    if (manager_update.id == current.id || manager_update.items.front().price != price + 10)
        throw std::runtime_error("the Management price update did not create a new version");

    const auto                          hr         = co_await repo.get_employee_by_nik("004");
    const auto                          hr_price   = manager_update.items.front().price;
    const std::vector<ile::PriceUpdate> hr_updates = {
        {item_id, hr_price + 10}
    };
    co_await repo.publish_branch_prices(hr, branch_id, hr_updates);
    const auto hr_update = co_await repo.get_branch_price_list(hr, branch_id);
    if (hr_update.id == manager_update.id || hr_update.items.front().price != hr_price + 10)
        throw std::runtime_error("HR could not publish a company-wide price update");

    bool denied = false;
    try {
        const std::vector<ile::PriceUpdate> unauthorized_updates = {
            {item_id, price + 20}
        };
        co_await repo.publish_branch_prices(leader, branch_id + 1, unauthorized_updates);
    } catch (const std::invalid_argument &) {
        denied = true;
    }
    if (!denied)
        throw std::runtime_error("a branch leader was allowed to update another branch");

    const auto staff = co_await repo.get_employee_by_nik("001");
    denied           = false;
    try {
        const std::vector<ile::PriceUpdate> unauthorized_updates = {
            {item_id, price + 30}
        };
        co_await repo.publish_branch_prices(staff, branch_id, unauthorized_updates);
    } catch (const std::invalid_argument &) {
        denied = true;
    }
    if (!denied)
        throw std::runtime_error("branch staff was allowed to publish prices");

    co_return true;
}

static auto exercise_transaction_workflow(ile::Repository &repo) -> boost::asio::awaitable<bool> {
    const auto employee = co_await repo.get_employee_by_nik("001");
    const auto catalog  = co_await repo.get_catalog_items();
    if (catalog.empty())
        throw std::invalid_argument("the catalog is empty");

    const auto transaction_id = co_await repo.create_transaction_draft(
        employee, "workflow-900001", "Workflow smoke test", "instagram", ile::TransactionType::Purchase
    );
    co_await repo.update_transaction_customer(
        employee, transaction_id, "workflow-900001", "Workflow smoke test", "instagram", ile::TransactionType::Purchase
    );
    auto draft  = co_await repo.get_transaction(employee, transaction_id);
    auto branch = co_await repo.get_branch(employee.branch_id);

    // Default step should be customer details with 3 clickable stepper links, Add item button, and no removed controls.
    const auto customer_html = ile::html::TransactionDetail(employee, branch, draft, catalog);
    if (customer_html.find("href=\"transactions?id=" + std::to_string(transaction_id) + "&step=customer\"") ==
            std::string::npos ||
        customer_html.find("href=\"transactions?id=" + std::to_string(transaction_id) + "&step=review\"") ==
            std::string::npos ||
        customer_html.find("href=\"transactions?id=" + std::to_string(transaction_id) + "&step=payment\"") ==
            std::string::npos ||
        customer_html.find("step=add") != std::string::npos)
        throw std::runtime_error("stepper should contain only customer, review, and payment links with relative URLs");
    if (customer_html.find("transaction-customer-form") == std::string::npos ||
        customer_html.find("value=\"add-item\"") == std::string::npos ||
        customer_html.find("transaction-upload-form") != std::string::npos ||
        customer_html.find("Mark ready for presentation") != std::string::npos)
        throw std::runtime_error("customer step rendered unexpected controls");
    if (customer_html.find("href=\"presentation?id=" + std::to_string(transaction_id) + "\"") == std::string::npos)
        throw std::runtime_error("draft transaction should allow opening presentation");

    // Requesting removed step=add should fall back to customer details.
    const auto removed_add_html = ile::html::TransactionDetail(employee, branch, draft, catalog, "add");
    if (removed_add_html.find("transaction-customer-form") == std::string::npos)
        throw std::runtime_error("removed step=add should default back to customer details");

    // Add item button creates an unmeasured item linked to today's latest price list.
    const auto quick_item_id = co_await repo.add_transaction_item(employee, transaction_id);
    auto       quick_review  = co_await repo.get_transaction(employee, transaction_id);
    const auto quick_review_html = ile::html::TransactionDetail(employee, branch, quick_review, catalog, "review");
    if (quick_review_html.find("transaction-upload-form") != std::string::npos ||
        quick_review_html.find("Mark ready for presentation") != std::string::npos ||
        quick_review_html.find("Foto perhiasan") == std::string::npos ||
        quick_review_html.find("Foto hasil timbangan") == std::string::npos ||
        quick_review_html.find("Foto hasil XRF") == std::string::npos ||
        quick_review_html.find("transaction-photo-placeholder") == std::string::npos ||
        quick_review_html.find("photo-upload-form") == std::string::npos ||
        quick_review_html.find("transaction-item-edit-form") == std::string::npos ||
        quick_review_html.find("name=\"catalog_item_id\"") == std::string::npos)
        throw std::runtime_error("review step is missing expected cards, SVG placeholders, upload forms, or editor");

    // Presentation list should include incomplete transactions.
    const auto presentable = co_await repo.get_presentable_transactions(employee);
    if (std::none_of(presentable.begin(), presentable.end(), [&](const ile::TransactionListItem &item) {
            return item.id == transaction_id;
        }))
        throw std::runtime_error("incomplete transaction should appear in presentable transactions");

    // Verify gold vs non-gold auto-calculation and latest daily price list selection.
    auto find_catalog_id = [&](std::string_view name, std::string_view variant) -> long long {
        for (const auto &entry : catalog)
            if (entry.name == name && entry.variant == variant)
                return entry.id;
        throw std::runtime_error("required catalog item missing for smoke test");
    };
    const auto gold_id     = find_catalog_id("Gold Bar", "LM Certi 2026");
    const auto silver_id   = find_catalog_id("Silver", "High");
    const auto tantalum_id = find_catalog_id("Tantalum", "Standard");

    const auto leader = co_await repo.get_employee_by_nik("002");
    co_await repo.publish_branch_prices(
        leader, employee.branch_id, {{gold_id, 1000000}, {silver_id, 20000}, {tantalum_id, 300000000}}
    );
    // Publish a second price list on the same day; the latest one must apply.
    co_await repo.publish_branch_prices(
        leader, employee.branch_id, {{gold_id, 1200000}, {silver_id, 30000}, {tantalum_id, 400000000}}
    );

    // Gold: unit_price * weight_grams (purity does NOT multiply gold).
    co_await repo.update_transaction_item(
        employee, transaction_id, quick_item_id, gold_id, 10000, 0.75, ile::ItemCondition::Good, 0, "Gold test"
    );
    auto gold_check = co_await repo.get_transaction(employee, transaction_id);
    if (gold_check.items.front().name != "Gold Bar" || gold_check.items.front().subtotal != 12000000)
        throw std::runtime_error("gold estimated price should multiply latest daily price by weight only");

    // Edit item category to Silver (non-gold): unit_price * weight_grams * purity.
    co_await repo.update_transaction_item(
        employee, transaction_id, quick_item_id, silver_id, 10000, 0.80, ile::ItemCondition::Good, 0, "Silver test"
    );
    auto silver_check = co_await repo.get_transaction(employee, transaction_id);
    if (silver_check.items.front().name != "Silver" || silver_check.items.front().variant != "High" ||
        silver_check.items.front().subtotal != 240000)
        throw std::runtime_error("non-gold estimated price should multiply latest daily price by weight and purity");

    // Edit item category to Tantalum (non-gold, kg unit): unit_price * (weight_grams/1000) * purity.
    co_await repo.update_transaction_item(
        employee, transaction_id, quick_item_id, tantalum_id, 100000, 0.90, ile::ItemCondition::Good, 0, "Tantalum test"
    );
    auto tantalum_check = co_await repo.get_transaction(employee, transaction_id);
    if (tantalum_check.items.front().name != "Tantalum" || tantalum_check.items.front().subtotal != 36000000)
        throw std::runtime_error("kg-unit non-gold estimated price calculation failed");

    // Restore to gold item and upload all 3 photos, then complete payment directly from Payment step.
    co_await repo.update_transaction_item(
        employee,
        transaction_id,
        quick_item_id,
        gold_id,
        12500,
        0.916,
        ile::ItemCondition::Good,
        0,
        "Measurement reviewed by another staff member"
    );
    co_await repo.update_transaction_photo(
        employee, transaction_id, quick_item_id, ile::MeasurementPhotoKind::Jewelry, "images/appraisal/workflow-jewelry.png"
    );
    co_await repo.update_transaction_photo(
        employee, transaction_id, quick_item_id, ile::MeasurementPhotoKind::Scale, "images/appraisal/workflow-scale.png"
    );
    co_await repo.update_transaction_photo(
        employee, transaction_id, quick_item_id, ile::MeasurementPhotoKind::Xrf, "images/appraisal/workflow-xrf.png"
    );
    auto review = co_await repo.get_transaction(employee, transaction_id);
    if (review.items.empty() || review.items.front().xrf_photo.empty() || review.items.front().subtotal != 15000000)
        throw std::runtime_error("transaction review data did not persist");

    // Payment should work directly from the Payment step without marking ready/confirming first.
    const auto payment_html = ile::html::TransactionDetail(employee, branch, review, catalog, "payment");
    if (payment_html.find("transaction-payment-form") == std::string::npos)
        throw std::runtime_error("payment step should expose payment form for unpaid transaction with items");
    co_await repo.record_transaction_payment(employee, transaction_id, ile::PaymentMethod::Cash, review.total);

    const auto completed = co_await repo.get_transaction(employee, transaction_id);
    if (completed.status != ile::TransactionStatus::Completed)
        throw std::runtime_error("transaction workflow did not complete");
    for (std::string_view step : {"customer", "review", "payment"}) {
        const auto completed_html = ile::html::TransactionDetail(employee, branch, completed, catalog, step);
        if (completed_html.find("transaction-customer-form") != std::string::npos ||
            completed_html.find("transaction-item-edit-form") != std::string::npos ||
            completed_html.find("value=\"add-item\"") != std::string::npos ||
            completed_html.find("photo-upload-form") != std::string::npos ||
            completed_html.find("transaction-payment-form") != std::string::npos)
            throw std::runtime_error("completed transaction detail still exposes editing or payment controls");
    }

    const auto history = co_await repo.get_transactions(employee);
    const auto entry   = std::find_if(history.begin(), history.end(), [&](const ile::TransactionListItem &item) {
        return item.id == transaction_id;
    });
    if (entry == history.end() || entry->can_edit)
        throw std::runtime_error("completed transaction history still allows editing");

    bool edit_denied = false;
    try {
        co_await repo.update_transaction_customer(
            employee, transaction_id, "workflow-900001", "Changed after payment", "instagram", ile::TransactionType::Purchase
        );
    } catch (const std::invalid_argument &) {
        edit_denied = true;
    }
    if (!edit_denied)
        throw std::runtime_error("Repository allowed customer edits after payment completion");

    fmt::println("{}", ile::html::CustomerPresentation(completed));
    co_return true;
}

static auto exercise_missing_today_price(ile::Repository &repo) -> boost::asio::awaitable<bool> {
    const auto employee       = co_await repo.get_employee_by_nik("001");
    const auto transaction_id = co_await repo.create_transaction_draft(
        employee, "no-price-001", "No Price Test", "instagram", ile::TransactionType::Purchase
    );
    bool rejected = false;
    try {
        co_await repo.add_transaction_item(employee, transaction_id);
    } catch (const std::invalid_argument &) {
        rejected = true;
    }
    if (!rejected)
        throw std::runtime_error("adding an item must fail when today's price list is not set");
    const auto after = co_await repo.get_transaction(employee, transaction_id);
    if (!after.items.empty())
        throw std::runtime_error("failed add-item must not persist an item");
    co_return true;
}

static auto render_page(ile::Repository &repo, std::string_view page) -> boost::asio::awaitable<bool> {
    if (page == "workflow-smoke")
        co_return co_await exercise_transaction_workflow(repo);
    if (page == "missing-price-smoke")
        co_return co_await exercise_missing_today_price(repo);
    if (page == "prices-smoke")
        co_return co_await exercise_price_workflow(repo);
    if (page == "employees-smoke")
        co_return co_await exercise_employee_workflow(repo);
    if (co_await render_dashboard(repo, page))
        co_return true;
    if (co_await render_transaction_page(repo, page))
        co_return true;
    if (co_await render_employee_management(repo, page))
        co_return true;
    if (co_await render_prices_page(repo, page))
        co_return true;
    co_return co_await render_attendance_page(repo, page);
}

int main(int argc, char **argv) {
    if (argc != 2) {
        std::fprintf(
            stderr,
            "Usage: test dashboard-{staff|leader|management|hr} | transactions | "
            "transaction-detail[-{customer|review|payment}] | presentation | "
            "customer-presentation | add-customer | transactions-filter | transactions-hr | "
            "transactions-management | "
            "employees-{management|hr|head-office} | employees-smoke | "
            "prices-{staff|leader|management|hr} | "
            "attendance-{checkin|checkout} | "
            "prices-smoke | workflow-smoke | missing-price-smoke\n"
        );
        return 2;
    }

    const auto  page          = std::string_view(argv[1]);
    const auto *database_path = std::getenv("ILE_DATABASE_PATH");
    if ((page == "workflow-smoke" || page == "missing-price-smoke" || page == "prices-smoke" || page == "employees-smoke") &&
        database_path == nullptr) {
        std::fprintf(stderr, "workflow smoke tests require ILE_DATABASE_PATH to point to a disposable database copy\n");
        return 2;
    }

    ile::Repository         repo{database_path == nullptr ? "database.db" : database_path, 1};
    boost::asio::io_context context;
    auto                    rendered_future = boost::asio::co_spawn(context, render_page(repo, page), boost::asio::use_future);
    context.run();
    const bool rendered = rendered_future.get();
    if (!rendered) {
        std::fprintf(stderr, "Unknown dashboard role: %s\n", argv[1]);
        return 2;
    }
}
