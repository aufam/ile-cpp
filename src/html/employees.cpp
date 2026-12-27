module;

#include <string>
#include <string_view>
#include <utility>

#include <mup/html.h>

module ile;
using namespace mup::html;

static auto escape_employee_html(std::string_view value) -> std::string {
    std::string escaped;
    escaped.reserve(value.size());
    for (const char character : value) {
        switch (character) {
        case '&': escaped += "&amp;"; break;
        case '<': escaped += "&lt;"; break;
        case '>': escaped += "&gt;"; break;
        case '"': escaped += "&quot;"; break;
        case '\'': escaped += "&#39;"; break;
        default: escaped += character; break;
        }
    }
    return escaped;
}

static auto managed_role_name(ile::Role role) -> std::string {
    switch (role) {
    case ile::Role::BranchStaff: return "Branch Staff";
    case ile::Role::BranchLeader: return "Branch Leader";
    case ile::Role::Management: return "Management";
    case ile::Role::HR: return "HR";
    }
    return "Unknown";
}

static auto managed_role_options(ile::Role selected_role) -> std::string {
    std::string options;
    options += option<>((value = "0"), selected = selected_role == ile::Role::BranchStaff, "Branch Staff");
    options += option<>((value = "1"), selected = selected_role == ile::Role::BranchLeader, "Branch Leader");
    options += option<>((value = "2"), selected = selected_role == ile::Role::Management, "Management");
    options += option<>((value = "3"), selected = selected_role == ile::Role::HR, "HR");
    return options;
}

static auto managed_branch_options(
    const std::vector<ile::PriceBranch> &branches, long long selected_branch, bool include_placeholder, bool allow_head_office
) -> std::string {
    std::string options;
    if (include_placeholder)
        options += option<>((value = ""), selected = selected_branch < 0, "Choose a branch or head office");
    if (allow_head_office)
        options += option<>((value = "0"), selected = selected_branch == 0, "Head office / no branch");

    for (const auto &branch : branches) {
        options += option<>(
            value = std::to_string(branch.id), selected = branch.id == selected_branch, escape_employee_html(branch.name)
        );
    }
    return options;
}

static auto employee_admin_body(
    const ile::Employee &actor, const ile::EmployeeAdminData &data, long long branch_filter_id, std::string_view message
) -> std::string {
    const auto new_branch_options = managed_branch_options(data.branches, -1, true, true);
    const auto new_employee_form  = form<
        (class_  = "employee-registration-form employee-management-form",
         action  = "employees",
         method  = "post",
         hx_post = "employees")
    >(ile::html::form_hidden("action", "add"),
      ile::html::form_hidden("branch_filter_id", std::to_string(branch_filter_id)),
      ile::html::form_field(
          "Employee ID (NIK)",
          input<>(class_ = "input", type = "text", name = "nik", maxlength = "32", required, placeholder = "Unique employee ID")
      ),
      ile::html::form_field(
          "Full name",
          input<>(class_ = "input", type = "text", name = "name", maxlength = "160", required, placeholder = "Employee name")
      ),
      ile::html::form_field(
          "Initial password", input<>(class_ = "input", type = "password", name = "password", minlength = "8", required)
      ),
      ile::html::form_field(
          "Role", mup::html::select<>((class_ = "select", name = "role"), managed_role_options(ile::Role::BranchStaff))
      ),
      ile::html::form_field("Branch", mup::html::select<>((class_ = "select", name = "branch_id", required), new_branch_options)),
      ile::html::form_field(
          "Monthly salary (IDR)",
          input<>(class_ = "input", type = "number", name = "salary", min = "0", step = "1000", value = "0", required)
      ),
      button<(class_ = "btn primary", type = "submit")>{"Add employee"});

    std::string employee_rows;
    for (const auto &employee : data.employees) {
        if (branch_filter_id >= 0 && employee.branch_id != branch_filter_id)
            continue;

        std::string identity = strong<>{escape_employee_html(employee.name)};
        identity += small<(class_ = "table-sub")>{escape_employee_html(employee.nik)};

        const auto status_badge = employee.active ? span<>(class_ = "badge green", span<(class_ = "dot")>{}, "Active")
                                                  : span<>(class_ = "badge gray", span<(class_ = "dot")>{}, "Inactive");

        std::string role_controls;
        if (employee.active && employee.nik != actor.nik) {
            role_controls = form<(class_ = "employee-role-form", action = "employees", method = "post", hx_post = "employees")>(
                ile::html::form_hidden("action", "change-role"),
                ile::html::form_hidden("branch_filter_id", std::to_string(branch_filter_id)),
                ile::html::form_hidden("employee_id", std::to_string(employee.id)),
                mup::html::select<>(
                    (class_ = "select", name = "role", aria_label = "Role for " + escape_employee_html(employee.name)),
                    managed_role_options(employee.role)
                ),
                mup::html::select<>(
                    (class_ = "select", name = "branch_id", aria_label = "Branch for " + escape_employee_html(employee.name)),
                    managed_branch_options(data.branches, employee.branch_id, false, true)
                ),
                button<(class_ = "btn secondary sm", type = "submit")>{"Save"}
            );
        } else if (employee.active) {
            role_controls = span<(class_ = "muted employee-self-note")>{"Your role"};
        }

        std::string account_action;
        if (!employee.active) {
            account_action =
                form<(class_ = "employee-account-form", action = "employees", method = "post", hx_post = "employees")>(
                    ile::html::form_hidden("action", "reactivate"),
                    ile::html::form_hidden("branch_filter_id", std::to_string(branch_filter_id)),
                    ile::html::form_hidden("employee_id", std::to_string(employee.id)),
                    button<(class_ = "btn secondary sm", type = "submit")>{"Reactivate"}
                );
        } else if (employee.nik != actor.nik) {
            account_action =
                form<(class_ = "employee-account-form", action = "employees", method = "post", hx_post = "employees")>(
                    ile::html::form_hidden("action", "remove"),
                    ile::html::form_hidden("branch_filter_id", std::to_string(branch_filter_id)),
                    ile::html::form_hidden("employee_id", std::to_string(employee.id)),
                    button<(class_ = "btn danger ghost sm", type = "submit")>{"Remove"}
                );
        } else {
            account_action = span<(class_ = "muted employee-self-note")>{"Signed-in account"};
        }

        employee_rows += tr<>(
            td<>{std::move(identity)},
            td<>{managed_role_name(employee.role)},
            td<>{escape_employee_html(employee.branch_name.empty() ? "Head office" : employee.branch_name)},
            td<>{status_badge},
            td<>(std::move(role_controls)),
            td<>(std::move(account_action))
        );
    }
    if (employee_rows.empty())
        employee_rows = tr<>(td<>(colspan = "6", "No employees match this branch filter."));

    std::string change_rows;
    for (const auto &change : data.recent_changes) {
        change_rows += tr<>(
            td<>{escape_employee_html(change.created_at)},
            td<>(strong<>{escape_employee_html(change.actor_name)}),
            td<>(
                strong<>{escape_employee_html(change.employee_name)},
                small<(class_ = "table-sub")>{escape_employee_html(change.employee_nik)}
            ),
            td<>{escape_employee_html(change.action)},
            td<>{escape_employee_html(change.details)}
        );
    }
    if (data.recent_changes.empty())
        change_rows = tr<>(td<>(colspan = "5", "Employee changes will appear here."));

    std::string result_message;
    if (!message.empty())
        result_message = div_<(class_ = "employee-admin-message", role = "status")>{escape_employee_html(message)};

    std::string branch_filter_options = option<>(value = "0", selected = branch_filter_id == 0, "Head office");
    for (const auto &branch : data.branches) {
        branch_filter_options += option<>(
            value = std::to_string(branch.id), selected = branch_filter_id == branch.id, escape_employee_html(branch.name)
        );
    }

    return div_<>(
        std::move(result_message),
        div_<(class_ = "employee-management-overview")>(
            section<(class_ = "card pad")>(
                div_<(class_ = "transaction-panel-heading")>(
                    span<(class_ = "eyebrow")>{"EMPLOYEE DIRECTORY"},
                    h3<>{"Add employee"},
                    p<>{"Create an account and assign its role and branch."}
                ),
                new_employee_form
            ),
            section<(class_ = "card employee-changes-card")>(
                div_<(class_ = "card-head")>(
                    div_<>(h3<>{"Recent employee changes"}, p<(class_ = "muted")>{"Latest account and role updates"})
                ),
                div_<(class_ = "table-wrap employee-changes-table-wrap")>(table<(class_ = "tbl employee-changes-table")>(
                    thead<>(tr<>(th<>{"When"}, th<>{"Changed by"}, th<>{"Employee"}, th<>{"Action"}, th<>{"Details"})),
                    tbody<>{std::move(change_rows)}
                ))
            )
        ),
        section<(class_ = "card employee-directory-card")>(
            div_<(class_ = "card-head")>(
                div_<>(h3<>{"Employees"}, p<(class_ = "muted")>{"Update roles or deactivate accounts without deleting history."}),
                form<(class_ = "employee-branch-filter", action = "employees", method = "get")>(
                    label<(class_ = "field")>(
                        span<(class_ = "lbl")>{"Filter by branch"},
                        mup::html::select<>((class_ = "select", name = "branch_id"), std::move(branch_filter_options))
                    ),
                    button<(class_ = "btn secondary sm", type = "submit")>{"Apply"}
                )
            ),
            div_<(class_ = "table-wrap employee-directory-table-wrap")>(table<(class_ = "tbl employee-directory-table")>(
                thead<>(
                    tr<>(th<>{"Employee"}, th<>{"Current role"}, th<>{"Branch"}, th<>{"Status"}, th<>{"Role / branch"}, th<>{})
                ),
                tbody<>{std::move(employee_rows)}
            ))
        )
    );
}

auto ile::html::EmployeeManagement(
    const Employee &employee, const Branch &branch, const EmployeeAdminData &data, long long branch_filter_id
) -> std::string {
    const auto content = div_<>(
        id     = "employee-management-content",
        class_ = "employee-management-page",
        employee_admin_body(employee, data, branch_filter_id, "")
    );
    return App(
        Page::Employees,
        employee,
        branch,
        content,
        "Employee Management",
        "Add employees, manage role and branch access, and review recent changes."
    );
}

auto ile::html::EmployeeManagementPartial(
    const Employee &employee, const Branch &, const EmployeeAdminData &data, long long branch_filter_id, std::string_view message
) -> std::string {
    return hx_partial<(id = "employee-management-content")>{employee_admin_body(employee, data, branch_filter_id, message)};
}
