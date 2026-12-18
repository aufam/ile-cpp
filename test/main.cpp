#include <cstdio>
#include <cstdlib>
#include <stdexcept>
#include <string_view>

import ile;
import fmt;

static auto render_dashboard(ile::Repository &repo, std::string_view page) -> bool {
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
        return false;

    const auto        employee = repo.get_employee_by_nik(nik);
    const ile::Branch branch   = employee.branch_id == 0 ? ile::Branch{} : repo.get_branch(employee.branch_id);
    const auto        data     = repo.get_dashboard_data(employee);

    fmt::println("{}", ile::html::Dashboard(employee, branch));
    switch (employee.role) {
    case ile::Role::BranchStaff:
        fmt::println("{}", ile::html::MyTransactions(data.transactions_today));
        fmt::println("{}", ile::html::MyPurchases(data.purchases_today, data.purchase_total_today));
        fmt::println("{}", ile::html::MySales(data.sales_today, data.sale_total_today));
        fmt::println("{}", ile::html::MyQueue(data.pending_transactions_today));
        fmt::println("{}", ile::html::TransactionActivity(data.transaction_activity));
        fmt::println("{}", ile::html::PersonalAttendance(data.employee_checked_in, data.employee_check_in_time));
        break;
    case ile::Role::BranchLeader:
        fmt::println("{}", ile::html::TotalTransactions(data.transactions_today));
        fmt::println("{}", ile::html::PurchaseSummary(data.purchases_today, data.purchase_total_today));
        fmt::println("{}", ile::html::SaleSummary(data.sales_today, data.sale_total_today));
        fmt::println("{}", ile::html::PendingTransactions(data.pending_transactions_today));
        fmt::println("{}", ile::html::TransactionActivity(data.transaction_activity));
        fmt::println("{}", ile::html::AttendanceSummary(data.present_employees, data.scheduled_employees, data.late_checkins));
        break;
    case ile::Role::Management:
        fmt::println("{}", ile::html::TotalTransactions(data.transactions_today));
        fmt::println("{}", ile::html::ActiveBranches(data.active_branches, data.total_branches));
        fmt::println("{}", ile::html::PurchaseSummary(data.purchases_today, data.purchase_total_today));
        fmt::println("{}", ile::html::SaleSummary(data.sales_today, data.sale_total_today));
        fmt::println("{}", ile::html::PendingTransactions(data.pending_transactions_today));
        fmt::println("{}", ile::html::TransactionActivity(data.transaction_activity));
        fmt::println("{}", ile::html::AttendanceSummary(data.present_employees, data.scheduled_employees, data.late_checkins));
        break;
    case ile::Role::HR:
        fmt::println("{}", ile::html::TotalEmployees(data.total_employees));
        fmt::println("{}", ile::html::PresentEmployees(data.present_employees, data.scheduled_employees));
        fmt::println("{}", ile::html::LateCheckIns(data.late_checkins));
        fmt::println("{}", ile::html::MissingCheckIns(data.missing_checkins));
        fmt::println("{}", ile::html::AttendanceActivity(data.attendance_activity));
        fmt::println("{}", ile::html::AttendanceSummary(data.present_employees, data.scheduled_employees, data.late_checkins));
        break;
    }

    return true;
}

static auto render_transaction_page(ile::Repository &repo, std::string_view page) -> bool {
    const auto employee = repo.get_employee_by_nik("001");
    const auto branch   = repo.get_branch(employee.branch_id);

    if (page == "transactions") {
        fmt::println("{}", ile::html::Transactions(employee, branch, repo.get_transactions(employee)));
        return true;
    }

    if (page == "transaction-detail") {
        const auto transactions = repo.get_transactions(employee);
        if (transactions.empty())
            return false;
        const auto transaction = repo.get_transaction(employee, transactions.front().id);
        fmt::println("{}", ile::html::TransactionDetail(employee, branch, transaction, repo.get_catalog_items()));
        return true;
    }

    if (page == "presentation") {
        fmt::println("{}", ile::html::Presentation(employee, branch, repo.get_presentable_transactions(employee)));
        return true;
    }

    if (page == "customer-presentation") {
        const auto transactions = repo.get_presentable_transactions(employee);
        if (transactions.empty())
            return false;
        fmt::println("{}", ile::html::CustomerPresentation(repo.get_transaction(employee, transactions.front().id)));
        return true;
    }

    return false;
}

static auto exercise_transaction_workflow(ile::Repository &repo) -> bool {
    const auto employee = repo.get_employee_by_nik("001");
    const auto catalog  = repo.get_catalog_items();
    if (catalog.empty())
        throw std::invalid_argument("the catalog is empty");

    const auto transaction_id =
        repo.create_transaction_draft(employee, 900001, "Workflow smoke test", ile::TransactionType::Purchase);
    repo.update_transaction_customer(employee, transaction_id, 900001, "Workflow smoke test", ile::TransactionType::Purchase);
    auto draft = repo.get_transaction(employee, transaction_id);
    fmt::println("{}", ile::html::TransactionDetail(employee, repo.get_branch(employee.branch_id), draft, catalog));

    const auto item_id = repo.add_transaction_item(
        employee,
        transaction_id,
        catalog.front().id,
        12500,
        0.916,
        ile::ItemCondition::Good,
        0,
        250000,
        "Workflow smoke measurement"
    );
    repo.update_transaction_photo(
        employee, transaction_id, item_id, ile::MeasurementPhotoKind::Jewelry, "images/appraisal/workflow-jewelry.png"
    );
    repo.update_transaction_photo(
        employee, transaction_id, item_id, ile::MeasurementPhotoKind::Scale, "images/appraisal/workflow-scale.png"
    );
    repo.update_transaction_photo(
        employee, transaction_id, item_id, ile::MeasurementPhotoKind::Xrf, "images/appraisal/workflow-xrf.png"
    );
    repo.update_transaction_item(
        employee,
        transaction_id,
        item_id,
        12500,
        0.916,
        ile::ItemCondition::Good,
        0,
        260000,
        "Measurement reviewed by another staff member"
    );
    repo.advance_transaction_to_review(employee, transaction_id);
    auto review = repo.get_transaction(employee, transaction_id);
    if (review.current_step != 3 || review.items.empty() || review.items.front().xrf_photo.empty())
        throw std::runtime_error("transaction review data did not persist");
    fmt::println("{}", ile::html::TransactionDetail(employee, repo.get_branch(employee.branch_id), review, catalog));

    repo.return_transaction_to_measurements(employee, transaction_id);
    repo.advance_transaction_to_review(employee, transaction_id);
    repo.submit_transaction(employee, transaction_id);
    auto submitted = repo.get_transaction(employee, transaction_id);
    fmt::println("{}", ile::html::TransactionDetail(employee, repo.get_branch(employee.branch_id), submitted, catalog));
    repo.record_transaction_payment(employee, transaction_id, ile::PaymentMethod::Cash, review.total);

    const auto completed = repo.get_transaction(employee, transaction_id);
    if (completed.status != ile::TransactionStatus::Completed)
        throw std::runtime_error("transaction workflow did not complete");
    fmt::println("{}", ile::html::CustomerPresentation(completed));
    return true;
}

int main(int argc, char **argv) {
    if (argc != 2) {
        std::fprintf(
            stderr,
            "Usage: test dashboard-{staff|leader|management|hr} | transactions | transaction-detail | presentation | "
            "customer-presentation | workflow-smoke\n"
        );
        return 2;
    }

    const auto  page          = std::string_view(argv[1]);
    const auto *database_path = std::getenv("ILE_DATABASE_PATH");
    if (page == "workflow-smoke" && database_path == nullptr) {
        std::fprintf(stderr, "workflow-smoke requires ILE_DATABASE_PATH to point to a disposable database copy\n");
        return 2;
    }

    ile::Repository repo = {
        .conn = ile::Repository::Connection(database_path == nullptr ? "database.db" : database_path),
        .mtx  = {},
    };

    const bool rendered = page == "workflow-smoke" ? exercise_transaction_workflow(repo)
                                                   : render_dashboard(repo, page) || render_transaction_page(repo, page);
    if (!rendered) {
        std::fprintf(stderr, "Unknown dashboard role: %s\n", argv[1]);
        return 2;
    }
}
