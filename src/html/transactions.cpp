module;

#include <algorithm>
#include <iomanip>
#include <string>
#include <sstream>
#include <string_view>
#include <utility>
#include <vector>

#include <mup/html.h>

module ile;
using namespace mup::html;

static auto escape_html(std::string_view value) -> std::string {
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

static auto transaction_page_url(long long transaction_id) -> std::string {
    return "transactions?id=" + std::to_string(transaction_id);
}

static auto normalize_transaction_step(std::string_view step) -> std::string_view {
    if (step == "add" || step == "review" || step == "payment" || step == "customer")
        return step;
    return "customer";
}

static auto transaction_step_url(long long transaction_id, std::string_view step) -> std::string {
    return transaction_page_url(transaction_id) + "&step=" + std::string(normalize_transaction_step(step));
}

static auto presentation_page_url(long long transaction_id) -> std::string {
    return "presentation?id=" + std::to_string(transaction_id);
}

static auto transaction_type_name(ile::TransactionType type) -> std::string {
    return type == ile::TransactionType::Purchase ? "Buy from customer" : "Sell to customer";
}

static auto transaction_status_name(ile::TransactionStatus status) -> std::string {
    switch (status) {
    case ile::TransactionStatus::Draft: return "Draft";
    case ile::TransactionStatus::InProgress: return "In progress";
    case ile::TransactionStatus::Completed: return "Completed";
    case ile::TransactionStatus::Cancelled: return "Cancelled";
    }
    return "Tidak diketahui";
}

static auto condition_name(ile::ItemCondition condition) -> std::string {
    switch (condition) {
    case ile::ItemCondition::Standard: return "Standar";
    case ile::ItemCondition::Good: return "Baik";
    case ile::ItemCondition::Excellent: return "Sangat baik";
    case ile::ItemCondition::Damaged: return "Rusak";
    case ile::ItemCondition::Incomplete: return "Tidak lengkap";
    }
    return "Tidak diketahui";
}

static auto weight_grams(long long weight_mg) -> std::string {
    const auto whole    = weight_mg / 1000;
    const auto fraction = weight_mg % 1000;
    auto       digits   = std::to_string(fraction);
    while (digits.size() < 3)
        digits.insert(digits.begin(), '0');
    return std::to_string(whole) + "." + digits;
}

static auto format_purity(double purity) -> std::string {
    std::ostringstream output;
    output << std::fixed << std::setprecision(1) << purity * 100.0;
    return output.str() + "%";
}

static auto format_purity_input(double purity) -> std::string {
    if (purity <= 0.0)
        return {};
    std::ostringstream output;
    output << std::fixed << std::setprecision(1) << purity * 100.0;
    return output.str();
}

static auto empty_photo_svg(std::string_view label) -> std::string {
    return "<svg class=\"transaction-photo-placeholder\" xmlns=\"http://www.w3.org/2000/svg\" viewBox=\"0 0 400 300\" "
           "role=\"img\" aria-label=\"" +
           escape_html(label) +
           " belum diunggah\">"
           "<rect width=\"400\" height=\"300\" fill=\"#f1f5f9\"/>"
           "<rect x=\"18\" y=\"18\" width=\"364\" height=\"264\" rx=\"14\" fill=\"#f8fafc\" stroke=\"#cbd5e1\" "
           "stroke-width=\"2\" stroke-dasharray=\"8 8\"/>"
           "<g transform=\"translate(160 92)\" fill=\"none\" stroke=\"#94a3b8\" stroke-width=\"4\" "
           "stroke-linecap=\"round\" stroke-linejoin=\"round\">"
           "<rect x=\"0\" y=\"8\" width=\"80\" height=\"60\" rx=\"10\"/>"
           "<circle cx=\"26\" cy=\"30\" r=\"7\"/>"
           "<path d=\"M8 58l22-22 16 15 12-11 14 18\"/>"
           "</g>"
           "<text x=\"200\" y=\"198\" text-anchor=\"middle\" font-family=\"sans-serif\" font-size=\"15\" "
           "font-weight=\"600\" fill=\"#64748b\">Foto belum diunggah</text>"
           "</svg>";
}

static auto render_measurement_photos_grid(
    long long transaction_id, std::string_view step, const ile::TransactionLineItem &item, bool can_edit
) -> std::string {
    std::string photos;
    const auto  upload_url =
        "transactions/photo?id=" + std::to_string(transaction_id) + "&step=" + std::string(normalize_transaction_step(step));
    const auto append_photo = [&](std::string_view path, std::string_view label, int kind) {
        const std::string media =
            path.empty() ? empty_photo_svg(label) : img<>(src = escape_html(path), alt = escape_html(label), loading = "lazy");

        std::string upload_control;
        if (can_edit) {
            const auto input_id = "photo-" + std::to_string(item.id) + "-" + std::to_string(kind);
            const auto btn_text = path.empty() ? "Upload foto" : "Ganti foto";
            upload_control      = form<>(
                class_      = "photo-upload-form",
                action      = upload_url,
                method      = "post",
                hx_post     = upload_url,
                hx_encoding = "multipart/form-data",
                enctype     = "multipart/form-data",
                ile::html::form_hidden("action", "upload-photo"),
                ile::html::form_hidden("item_id", std::to_string(item.id)),
                ile::html::form_hidden("photo_kind", std::to_string(kind)),
                mup::html::label<>(
                    class_ = "btn secondary sm photo-upload-btn",
                    mup::RuntimeAttr{"for=\"" + input_id + "\""},
                    span<>{btn_text},
                    input<>(
                        id     = input_id,
                        type   = "file",
                        name   = "image",
                        class_ = "sr-only",
                        accept = "image/jpeg,image/png,image/webp,image/heic,image/heif,.jpg,.jpeg,.png,.webp,.heic,.heif",
                        required,
                        mup::RuntimeAttr{"onchange=\"this.form.requestSubmit()\""}
                    )
                ),
                "<noscript><button class=\"btn secondary sm photo-upload-btn\" type=\"submit\">" + std::string(btn_text) +
                    "</button></noscript>"
            );
        }

        photos += article<(class_ = "transaction-photo")>(
            div_<(class_ = "transaction-photo-media")>{media}, p<>{escape_html(label)}, std::move(upload_control)
        );
    };

    append_photo(item.jewelry_photo, "Foto perhiasan", static_cast<int>(ile::MeasurementPhotoKind::Jewelry));
    append_photo(item.scale_photo, "Foto hasil timbangan", static_cast<int>(ile::MeasurementPhotoKind::Scale));
    append_photo(item.xrf_photo, "Foto hasil XRF", static_cast<int>(ile::MeasurementPhotoKind::Xrf));

    return div_<(class_ = "photos-grid transaction-photos")>{std::move(photos)};
}

static auto render_measurement_photos(const ile::TransactionLineItem &item) -> std::string {
    return render_measurement_photos_grid(0, "review", item, false);
}

auto ile::html::form_field(std::string label, std::string control) -> std::string {
    return mup::html::label<(class_ = "field")>(span<(class_ = "lbl")>{std::move(label)}, std::move(control));
}

auto ile::html::form_hidden(std::string field_name, std::string field_value) -> std::string {
    return input<>(type = "hidden", name = std::move(field_name), value = escape_html(field_value));
}

auto ile::html::transaction_status_badge(TransactionStatus status) -> std::string {
    const std::string tone = status == TransactionStatus::Draft        ? "gray"
                             : status == TransactionStatus::InProgress ? "blue"
                             : status == TransactionStatus::Completed  ? "green"
                                                                       : "red";
    return span<>(class_ = "badge " + tone, span<(class_ = "dot")>{}, transaction_status_name(status));
}

static auto transaction_record_badge(const ile::TransactionRecord &transaction) -> std::string {
    const std::string stage = transaction.status == ile::TransactionStatus::Completed   ? "Completed"
                              : transaction.status == ile::TransactionStatus::Cancelled ? "Cancelled"
                              : transaction.items.empty()                               ? "Draft"
                              : !transaction.is_today                                   ? "Expired"
                                                                                        : "In progress";
    const std::string tone  = stage == "Completed"     ? "green"
                              : stage == "Cancelled"   ? "red"
                              : stage == "Expired"     ? "amber"
                              : stage == "In progress" ? "blue"
                                                       : "gray";
    return span<>(class_ = "badge " + tone, span<(class_ = "dot")>{}, stage);
}

static auto transaction_stage_badge(const ile::TransactionListItem &transaction) -> std::string {
    const std::string stage = transaction.status == ile::TransactionStatus::Completed   ? "Completed"
                              : transaction.status == ile::TransactionStatus::Cancelled ? "Cancelled"
                              : transaction.item_count == 0                             ? "Draft"
                              : transaction.expired                                     ? "Expired"
                                                                                        : "In progress";
    const std::string tone  = stage == "Completed"     ? "green"
                              : stage == "Cancelled"   ? "red"
                              : stage == "Expired"     ? "amber"
                              : stage == "In progress" ? "blue"
                                                       : "gray";
    return span<>(class_ = "badge " + tone, span<(class_ = "dot")>{}, stage);
}

static auto transaction_history_table(const ile::Employee &employee, const std::vector<ile::TransactionListItem> &transactions)
    -> std::string {
    const bool  company_scope = employee.role == ile::Role::Management || employee.role == ile::Role::HR;
    const bool  branch_role   = employee.role == ile::Role::BranchStaff || employee.role == ile::Role::BranchLeader;
    std::string rows;
    for (const auto &transaction : transactions) {
        std::string customer_cell = strong<>{escape_html(transaction.customer_name)};
        if (!transaction.customer_identifier.empty())
            customer_cell += small<(class_ = "table-sub")>{escape_html(transaction.customer_identifier)};
        const bool  may_edit = branch_role && transaction.can_edit;
        const bool  may_show = (branch_role || company_scope) && transaction.status != ile::TransactionStatus::Cancelled;
        std::string row_actions;
        if (company_scope && may_show) {
            row_actions += a<>(class_ = "btn primary sm", href = presentation_page_url(transaction.id), "Show");
        } else {
            row_actions =
                a<>(class_ = "btn secondary sm", href = transaction_page_url(transaction.id), may_edit ? "Edit" : "View");
            if (may_show)
                row_actions += a<>(class_ = "btn primary sm", href = presentation_page_url(transaction.id), "Show");
        }

        rows += tr<>(
            td<>{escape_html(transaction.transaction_number)},
            td<>{std::move(customer_cell)},
            td<>{transaction_type_name(transaction.type)},
            td<>{escape_html(transaction.transaction_date)},
            td<>{escape_html(transaction.appraiser_name)},
            company_scope ? td<>{escape_html(transaction.branch_name)} : std::string{},
            td<>{std::to_string(transaction.item_count)},
            td<>{transaction_stage_badge(transaction)},
            td<(class_ = "num")>{format_idr(transaction.total)},
            td<>(div_<(class_ = "transaction-row-actions")>{std::move(row_actions)})
        );
    }

    if (transactions.empty()) {
        rows = tr<>(td<>(
            colspan = company_scope ? std::string("10") : std::string("9"),
            div_<(class_ = "empty compact-empty")>(
                span<(class_ = "icon")>{"◆"}, h4<>{"No transactions found"}, p<>{"Try changing the filters or date range."}
            )
        ));
    }

    const std::string branch_heading = company_scope ? std::string(th<>{"Branch"}) : std::string{};
    return div_<(class_ = "table-wrap transaction-table-wrap")>(table<(class_ = "tbl transaction-table")>(
        thead<>(tr<>(
            th<>{"Transaction"},
            th<>{"Customer"},
            th<>{"Type"},
            th<>{"Date"},
            th<>{"Appraiser"},
            branch_heading,
            th<>{"Items"},
            th<>{"Status"},
            th<(class_ = "num")>{"Total"},
            th<>{}
        )),
        tbody<>{std::move(rows)}
    ));
}

auto ile::html::AddCustomer(const Employee &employee, const Branch &branch) -> std::string {
    const auto content = div_<>(
        div_<(class_ = "page-title-row")>(div_<>(
            span<(class_ = "eyebrow")>{"APPRAISAL INTAKE"},
            h2<(class_ = "page-heading")>{"Add customer"},
            p<(class_ = "page-lead")>{
                "Start with a customer name and transaction type. An ID is optional for a quick price check."
            }
        )),
        section<(class_ = "card pad add-customer-card")>(
            div_<(class_ = "transaction-panel-heading")>(
                span<(class_ = "eyebrow")>{"NEW CUSTOMER"},
                h3<>{"Customer details"},
                p<>{"A full or short name is fine. Add an ID only when the customer has one available."}
            ),
            form<(class_ = "transaction-create-form", action = "transactions", method = "post", hx_post = "transactions")>(
                form_hidden("action", "create"),
                form_field(
                    "Customer name",
                    input<(
                        class_    = "input",
                        type      = "text",
                        name      = "customer_name",
                        maxlength = "160",
                        required,
                        placeholder = "Full name or short name"
                    )>
                ),
                form_field(
                    "Customer ID (optional)",
                    input<(
                        class_      = "input",
                        type        = "text",
                        name        = "customer_identifier",
                        maxlength   = "100",
                        placeholder = "National ID, passport, or phone number"
                    )>
                ),
                form_field(
                    "Transaction type",
                    mup::html::select<(class_ = "select", name = "type", required)>(
                        option<(value = "")>{"Choose a transaction type"},
                        option<(value = "0")>{"Buy jewelry from customer"},
                        option<(value = "1")>{"Sell jewelry to customer"}
                    )
                ),
                form_field(
                    "How did you hear about us?",
                    mup::html::select<(class_ = "select", name = "customer_source", required)>(
                        option<(value = "")>{"Choose a source"},
                        option<(value = "instagram")>{"Instagram"},
                        option<(value = "radio")>{"Radio"}
                    )
                ),
                button<(class_ = "btn primary lg", type = "submit")>{"Add customer"}
            )
        )
    );

    return App(
        Page::Transactions,
        employee,
        branch,
        content,
        "Add Customer",
        "Start an appraisal or provide a quick jewelry price check.",
        true
    );
}

auto ile::html::TransactionHistoryPartial(const Employee &employee, const std::vector<TransactionListItem> &transactions)
    -> std::string {
    return hx_partial<(id = "transaction-table")>{transaction_history_table(employee, transactions)};
}

auto ile::html::Transactions(
    const Employee                         &employee,
    const Branch                           &branch,
    const std::vector<TransactionListItem> &transactions,
    const TransactionFilters               &filters,
    const std::vector<PriceBranch>         &branches
) -> std::string {
    const bool  company_scope  = employee.role == Role::Management || employee.role == Role::HR;
    std::string branch_options = option<>(value = "0", selected = filters.branch_id == 0, "All branches");
    for (const auto &filter_branch : branches) {
        branch_options += option<>(
            value    = std::to_string(filter_branch.id),
            selected = filters.branch_id == filter_branch.id,
            escape_html(filter_branch.name)
        );
    }

    std::string filter_fields = form_field(
        "From date", input<>(class_ = "input", type = "date", name = "date_from", value = escape_html(filters.date_from))
    );
    filter_fields +=
        form_field("To date", input<>(class_ = "input", type = "date", name = "date_to", value = escape_html(filters.date_to)));
    filter_fields += form_field(
        "Appraiser",
        input<>(
            class_      = "input",
            type        = "search",
            name        = "appraiser",
            value       = escape_html(filters.appraiser),
            placeholder = "Name or employee ID"
        )
    );
    filter_fields += form_field(
        "Customer",
        input<>(
            class_      = "input",
            type        = "search",
            name        = "customer_name",
            value       = escape_html(filters.customer_name),
            placeholder = "Full or short name"
        )
    );
    if (company_scope) {
        filter_fields +=
            form_field("Branch", mup::html::select<>((class_ = "select", name = "branch_id"), std::move(branch_options)));
    }
    filter_fields += form_field(
        "Item",
        input<>(
            class_      = "input",
            type        = "search",
            name        = "item_name",
            value       = escape_html(filters.item_name),
            placeholder = "Name or variant"
        )
    );
    filter_fields += form_field(
        "Transaction type",
        mup::html::select<>(
            (class_ = "select", name = "type"),
            option<>(value = "-1", selected = filters.type == -1, "All types"),
            option<>(value = "0", selected = filters.type == 0, "Buy from customer"),
            option<>(value = "1", selected = filters.type == 1, "Sell to customer")
        )
    );

    const auto filters_form =
        form<(class_ = "transaction-history-filters", action = "transactions", method = "post", hx_post = "transactions")>(
            form_hidden("action", "filter"),
            div_<(class_ = "transaction-filter-grid")>{std::move(filter_fields)},
            div_<(class_ = "transaction-filter-footer")>(
                small<>{"Showing today's transactions by default. Choose a date or range to search history."},
                button<(class_ = "btn primary sm", type = "submit")>{"Apply filters"}
            )
        );

    const auto history_panel = section<(class_ = "card transaction-panel")>(
        div_<(class_ = "card-head transaction-list-head")>(div_<>(
            h3<>{"Transaction history"},
            p<(class_ = "muted")>{
                company_scope                              ? "Company-wide history. Select a branch to narrow the results."
                : employee.role == ile::Role::BranchLeader ? "Transactions created in " + escape_html(branch.name) + "."
                                                           : "Transactions created by you."
            }
        )),
        filters_form,
        div_<>(id = "transaction-table", transaction_history_table(employee, transactions))
    );

    const auto content = div_<>(
        div_<(class_ = "page-title-row")>(div_<>(
            span<(class_ = "eyebrow")>{"DAILY TRANSACTION RECAP"},
            h2<(class_ = "page-heading")>{"Transaction history"},
            p<(class_ = "page-lead")>{"Filter appraisals by date, customer, appraiser, item, and transaction type."}
        )),
        history_panel
    );

    return App(Page::Transactions, employee, branch, content);
}

static auto customer_source_name(std::string_view source) -> std::string {
    if (source == "instagram")
        return "Instagram";
    if (source == "radio")
        return "Radio";
    return "—";
}

// Shared by the full-page and partial transaction-detail responses.
namespace ile::html {
    static auto transaction_detail_content(
        const Employee                 &employee,
        const Branch                   &branch,
        const TransactionRecord        &transaction,
        const std::vector<CatalogItem> &catalog,
        std::string_view                requested_step
    ) -> std::string {
        const auto active_step = normalize_transaction_step(requested_step);
        const auto step_url    = transaction_step_url(transaction.id, active_step);
        const bool branch_role = employee.role == Role::BranchStaff || employee.role == Role::BranchLeader;
        const bool can_edit    = branch_role && transaction.is_today && transaction.status != TransactionStatus::Completed &&
                                 transaction.status != TransactionStatus::Cancelled &&
                                 transaction.payment_status == PaymentStatus::Unpaid && transaction.paid_amount == 0;

        auto stepper_link = [&](int number, std::string_view slug, std::string label, bool done) {
            const bool        is_current = active_step == slug;
            const std::string state      = is_current ? " current" : done ? " done" : "";
            const auto        href_url   = transaction_step_url(transaction.id, slug);
            return a<>(
                class_ = "step" + state,
                href   = href_url,
                is_current ? mup::RuntimeAttr{"aria-current=\"step\""} : mup::RuntimeAttr{""},
                span<(class_ = "idx")>{std::to_string(number)},
                std::move(label)
            );
        };

        const bool completed = transaction.status == TransactionStatus::Completed;
        const auto stepper   = nav<(class_ = "stepper", aria_label = "Transaction steps")>(
            stepper_link(1, "customer", "Customer details", !transaction.customer_name.empty()),
            stepper_link(2, "add", "Add new", !transaction.items.empty()),
            stepper_link(3, "review", "Review", completed),
            stepper_link(4, "payment", "Payment", completed)
        );

        std::string step_panel;

        if (active_step == "customer") {
            if (can_edit) {
                step_panel = section<(class_ = "card pad transaction-step-card")>(
                    div_<(class_ = "transaction-panel-heading")>(
                        span<(class_ = "eyebrow")>{"STEP 1"},
                        h3<>{"Customer details"},
                        p<>{"Update the customer's details and transaction type."}
                    ),
                    form<>(
                        class_  = "form-grid transaction-customer-form",
                        action  = step_url,
                        method  = "post",
                        hx_post = step_url,
                        form_hidden("action", "update-customer"),
                        form_field(
                            "Customer name",
                            input<>(
                                type      = "text",
                                name      = "customer_name",
                                class_    = "input",
                                value     = escape_html(transaction.customer_name),
                                maxlength = "160",
                                required
                            )
                        ),
                        form_field(
                            "Customer ID (optional)",
                            input<>(
                                type        = "text",
                                name        = "customer_identifier",
                                class_      = "input",
                                value       = escape_html(transaction.customer_identifier),
                                maxlength   = "100",
                                placeholder = "National ID, passport, or phone number"
                            )
                        ),
                        form_field(
                            "How did you hear about us?",
                            mup::html::select<>(
                                name   = "customer_source",
                                class_ = "select",
                                required,
                                option<>((value = ""), selected = transaction.customer_source.empty(), "Choose a source"),
                                option<>(
                                    (value = "instagram"), selected = (transaction.customer_source == "instagram"), "Instagram"
                                ),
                                option<>((value = "radio"), selected = (transaction.customer_source == "radio"), "Radio")
                            )
                        ),
                        form_field(
                            "Transaction type",
                            mup::html::select<>(
                                name   = "type",
                                class_ = "select",
                                option<>(
                                    (value = "0"), selected = (transaction.type == TransactionType::Purchase), "Buy from customer"
                                ),
                                option<>(
                                    (value = "1"), selected = (transaction.type == TransactionType::Sale), "Sell to customer"
                                )
                            )
                        ),
                        div_<(class_ = "form-actions transaction-step-actions")>(
                            button<(class_ = "btn primary", type = "submit")>{"Save customer details"}
                        )
                    )
                );
            } else {
                const auto state_note = transaction.status == TransactionStatus::Completed
                                            ? "This transaction is completed and can no longer be edited."
                                        : transaction.status == TransactionStatus::Cancelled
                                            ? "This transaction is cancelled and can no longer be edited."
                                        : !transaction.is_today
                                            ? "This transaction is from an earlier day and can no longer be changed."
                                        : !branch_role ? "Only Branch Staff and Branch Leaders can edit this transaction."
                                                       : "Payment has started; this transaction can no longer be edited.";
                step_panel            = section<(class_ = "card pad transaction-step-card")>(
                    div_<(class_ = "transaction-panel-heading")>(
                        span<(class_ = "eyebrow")>{"CUSTOMER DETAILS"}, h3<>{"Customer information"}, p<>{state_note}
                    ),
                    div_<(class_ = "detail-summary transaction-customer-summary")>(
                        div_<>(small<>{"Customer name"}, strong<>{escape_html(transaction.customer_name)}),
                        div_<>(
                            small<>{"Customer ID"},
                            strong<>{transaction.customer_identifier.empty() ? "—" : escape_html(transaction.customer_identifier)}
                        ),
                        div_<>(small<>{"Source"}, strong<>{customer_source_name(transaction.customer_source)}),
                        div_<>(small<>{"Transaction type"}, strong<>{transaction_type_name(transaction.type)})
                    )
                );
            }
        } else if (active_step == "add") {
            if (can_edit) {
                std::string catalog_options;
                for (const auto &item : catalog) {
                    catalog_options += option<>(
                        value = std::to_string(item.id),
                        escape_html(item.name + (item.variant.empty() ? "" : " · " + item.variant))
                    );
                }

                const std::string added_summary =
                    transaction.items.empty() ? std::string{}
                                              : div_<(class_ = "transaction-added-summary")>(
                                                    span<>{
                                                        std::to_string(transaction.items.size()) +
                                                        (transaction.items.size() == 1 ? " item added to this transaction."
                                                                                       : " items added to this transaction.")
                                                    },
                                                    a<>(class_ = "btn secondary sm",
                                                        href   = transaction_step_url(transaction.id, "review"),
                                                        "Open Review →")
                                                );

                step_panel = section<(class_ = "card pad transaction-step-card")>(
                    div_<(class_ = "transaction-panel-heading")>(
                        span<(class_ = "eyebrow")>{"STEP 2"},
                        h3<>{"Add new item"},
                        p<>{"Select the catalog item and enter the estimated value. Complete measurements and photos in Review."}
                    ),
                    form<>(
                        class_  = "transaction-form transaction-add-form",
                        action  = step_url,
                        method  = "post",
                        hx_post = step_url,
                        form_hidden("action", "add-item"),
                        div_<(class_ = "form-grid transaction-add-grid")>(
                            form_field(
                                "Catalog item",
                                mup::html::select<>(name = "item_id", class_ = "select", required, std::move(catalog_options))
                            ),
                            form_field(
                                "Estimated value (IDR)",
                                input<>(
                                    type   = "number",
                                    name   = "subtotal",
                                    class_ = "input",
                                    min    = "1",
                                    step   = "1",
                                    required,
                                    placeholder = "Enter the estimated value"
                                )
                            )
                        ),
                        div_<(class_ = "form-actions transaction-step-actions")>(
                            button<(class_ = "btn primary", type = "submit")>{"Add item"}
                        )
                    ),
                    added_summary
                );
            } else {
                step_panel = section<(class_ = "card pad transaction-step-card")>(
                    div_<(class_ = "transaction-panel-heading")>(
                        span<(class_ = "eyebrow")>{"READ ONLY"},
                        h3<>{"Cannot add new items"},
                        p<>{"This transaction can no longer be modified."}
                    ),
                    div_<(class_ = "form-actions transaction-step-actions")>(a<>(
                        class_ = "btn secondary", href = transaction_step_url(transaction.id, "review"), "View items in Review"
                    ))
                );
            }
        } else if (active_step == "review") {
            std::string item_cards;
            for (const auto &item : transaction.items) {
                std::string remove_button;
                std::string measurement_editor;
                if (can_edit) {
                    remove_button = form<>(
                        class_  = "inline-form",
                        action  = step_url,
                        method  = "post",
                        hx_post = step_url,
                        form_hidden("action", "remove-item"),
                        form_hidden("item_id", std::to_string(item.id)),
                        button<(class_ = "btn danger ghost sm", type = "submit")>{"Hapus item"}
                    );
                    measurement_editor = details<(class_ = "transaction-edit-details")>(
                        summary<>{"Ubah hasil pengukuran"},
                        form<>(
                            class_  = "form-grid transaction-item-edit-form",
                            action  = step_url,
                            method  = "post",
                            hx_post = step_url,
                            form_hidden("action", "update-item"),
                            form_hidden("item_id", std::to_string(item.id)),
                            form_field(
                                "Berat (gram)",
                                input<>(
                                    type        = "number",
                                    name        = "weight_grams",
                                    class_      = "input",
                                    min         = "0",
                                    step        = "0.001",
                                    value       = item.weight_mg > 0 ? weight_grams(item.weight_mg) : std::string{},
                                    placeholder = "Contoh: 10.250"
                                )
                            ),
                            form_field(
                                "Kadar terukur (%)",
                                input<>(
                                    type        = "number",
                                    name        = "purity_percent",
                                    class_      = "input",
                                    min         = "0",
                                    max         = "100",
                                    step        = "0.1",
                                    value       = format_purity_input(item.purity),
                                    placeholder = "Contoh: 91.6"
                                )
                            ),
                            form_field(
                                "Kondisi",
                                mup::html::select<>(
                                    name   = "condition",
                                    class_ = "select",
                                    option<>((value = "0"), selected = (item.condition == ItemCondition::Standard), "Standar"),
                                    option<>((value = "1"), selected = (item.condition == ItemCondition::Good), "Baik"),
                                    option<>(
                                        (value = "2"), selected = (item.condition == ItemCondition::Excellent), "Sangat baik"
                                    ),
                                    option<>((value = "3"), selected = (item.condition == ItemCondition::Damaged), "Rusak"),
                                    option<>(
                                        (value = "4"), selected = (item.condition == ItemCondition::Incomplete), "Tidak lengkap"
                                    )
                                )
                            ),
                            form_field(
                                "Nilai hasil taksiran (Rp)",
                                input<>(
                                    type   = "number",
                                    name   = "subtotal",
                                    class_ = "input",
                                    min    = "1",
                                    step   = "1",
                                    value  = std::to_string(item.subtotal),
                                    required
                                )
                            ),
                            form_field(
                                "Adjustment (IDR)",
                                input<>(
                                    type   = "number",
                                    name   = "adjustment",
                                    class_ = "input",
                                    min    = "0",
                                    step   = "1",
                                    value  = std::to_string(item.adjustment)
                                )
                            ),
                            form_field(
                                "Catatan pengukuran",
                                textarea<>(
                                    name      = "appraisal_notes",
                                    class_    = "input",
                                    rows      = "3",
                                    maxlength = "1000",
                                    escape_html(item.appraisal_notes)
                                )
                            ),
                            button<(class_ = "btn secondary", type = "submit")>{"Simpan perubahan"}
                        )
                    );
                }

                item_cards += article<(class_ = "transaction-measurement-card")>(
                    div_<(class_ = "transaction-measurement-top")>(
                        div_<>(
                            span<(class_ = "eyebrow")>{"HASIL PENGUKURAN"},
                            h3<>{escape_html(item.name)},
                            p<(class_ = "muted")>{escape_html(item.variant)}
                        ),
                        std::move(remove_button)
                    ),
                    div_<(class_ = "transaction-measurement-facts")>(
                        div_<>(
                            small<>{"Berat"}, strong<>{item.weight_mg > 0 ? weight_grams(item.weight_mg) + " g" : "Belum diukur"}
                        ),
                        div_<>(small<>{"Kadar"}, strong<>{item.purity > 0.0 ? format_purity(item.purity) : "Belum diukur"}),
                        div_<>(small<>{"Kondisi"}, strong<>{condition_name(item.condition)}),
                        div_<>(small<>{"Nilai taksiran"}, strong<>{format_idr(item.subtotal)})
                    ),
                    item.appraisal_notes.empty() ? std::string{}
                                                 : p<(class_ = "transaction-appraisal-note")>{escape_html(item.appraisal_notes)},
                    render_measurement_photos_grid(transaction.id, active_step, item, can_edit),
                    std::move(measurement_editor)
                );
            }

            if (transaction.items.empty()) {
                item_cards = div_<(class_ = "empty compact-empty")>(
                    span<(class_ = "icon")>{"◇"},
                    h4<>{"Belum ada hasil pengukuran"},
                    p<>{"Tambahkan item terlebih dahulu di langkah Add new."},
                    can_edit ? a<>(class_ = "btn primary sm", href = transaction_step_url(transaction.id, "add"), "Add new item")
                             : std::string{}
                );
            }

            step_panel = section<(class_ = "card pad")>(
                div_<(class_ = "transaction-panel-heading")>(
                    span<(class_ = "eyebrow")>{"STEP 3"},
                    h3<>{"Review & measurements"},
                    p<>{can_edit ? "Edit measurement details in place and upload or replace each photo directly below its slot."
                                 : "Measurement details and photos recorded for this transaction."}
                ),
                div_<(class_ = "transaction-measurement-list")>{std::move(item_cards)}
            );
        } else if (active_step == "payment") {
            if (transaction.status == TransactionStatus::Completed) {
                step_panel = section<(class_ = "card pad transaction-complete-panel")>(div_<(class_ = "success-hero")>(
                    div_<(class_ = "mark")>{"✓"},
                    h3<>{"Transaction completed"},
                    p<>{"Full payment is recorded. Customer presentation is available."}
                ));
            } else if (transaction.status == TransactionStatus::Cancelled) {
                step_panel = section<(class_ = "card pad transaction-complete-panel")>(div_<(class_ = "empty")>(
                    span<(class_ = "icon")>{"×"}, h3<>{"Transaction cancelled"}, p<>{"This transaction can no longer be edited."}
                ));
            } else if (can_edit) {
                const auto outstanding = std::max(0LL, transaction.total - transaction.paid_amount);
                if (transaction.items.empty() || outstanding <= 0) {
                    step_panel = section<(class_ = "card pad transaction-payment-panel")>(
                        div_<(class_ = "transaction-panel-heading")>(
                            span<(class_ = "eyebrow")>{"STEP 4"},
                            h3<>{"Payment"},
                            p<>{"Add at least one item with an estimated value before recording payment."}
                        ),
                        div_<(class_ = "form-actions transaction-step-actions")>(
                            a<>(class_ = "btn primary", href = transaction_step_url(transaction.id, "add"), "Add new item")
                        )
                    );
                } else {
                    step_panel = section<(class_ = "card pad transaction-payment-panel")>(
                        div_<(class_ = "transaction-panel-heading")>(
                            span<(class_ = "eyebrow")>{"STEP 4"},
                            h3<>{"Complete this transaction"},
                            p<>{"Record the full remaining balance; partial payment is not available."}
                        ),
                        div_<(class_ = "detail-summary")>(
                            div_<>(small<>{"Total"}, strong<>{format_idr(transaction.total)}),
                            div_<>(small<>{"Paid"}, strong<>{format_idr(transaction.paid_amount)}),
                            div_<>(small<>{"Amount due"}, strong<>{format_idr(outstanding)})
                        ),
                        form<>(
                            class_  = "form-grid transaction-payment-form",
                            action  = step_url,
                            method  = "post",
                            hx_post = step_url,
                            form_hidden("action", "payment"),
                            form_field(
                                "Payment method",
                                mup::html::select<>(
                                    name   = "method",
                                    class_ = "select",
                                    option<(value = "0")>{"Cash"},
                                    option<(value = "1")>{"Bank transfer"},
                                    option<(value = "2")>{"Other"}
                                )
                            ),
                            button<(class_ = "btn primary", type = "submit")>{"Record full payment"}
                        )
                    );
                }
            } else {
                const auto state_title = transaction.is_today ? "Read-only transaction" : "Expired transaction";
                const auto state_note  = !transaction.is_today
                                             ? "This transaction is from an earlier day and can no longer be changed."
                                         : !branch_role ? "Only Branch Staff and Branch Leaders can record payment."
                                                        : "Payment has started; this transaction can no longer be edited.";
                step_panel             = section<(class_ = "card pad transaction-payment-panel")>(
                    div_<(class_ = "transaction-panel-heading")>(
                        span<(class_ = "eyebrow")>{transaction.is_today ? "READ ONLY" : "EXPIRED"},
                        h3<>{state_title},
                        p<>{state_note}
                    ),
                    div_<(class_ = "detail-summary")>(
                        div_<>(small<>{"Total"}, strong<>{format_idr(transaction.total)}),
                        div_<>(small<>{"Paid"}, strong<>{format_idr(transaction.paid_amount)})
                    )
                );
            }
        }

        std::string present_link;
        if (transaction.status != TransactionStatus::Cancelled) {
            const auto presentation_url = presentation_page_url(transaction.id);
            present_link = a<>((class_ = "btn secondary"), (href = presentation_url), "Show customer presentation");
        }

        const auto content = div_<>(
            div_<(class_ = "page-title-row")>(
                div_<>(
                    a<(class_ = "back-link", href = "transactions")>{"← Semua transaksi"},
                    span<(class_ = "eyebrow")>{escape_html(transaction.transaction_number)},
                    h2<(class_ = "page-heading")>{escape_html(transaction.customer_name)},
                    p<(class_ = "page-lead")>{
                        transaction_type_name(transaction.type) + " · " +
                        escape_html(branch.name.empty() ? transaction.branch_name : branch.name)
                    }
                ),
                div_<(class_ = "action-row")>(transaction_record_badge(transaction), std::move(present_link))
            ),
            stepper,
            section<(class_ = "card pad transaction-overview-card")>(div_<(class_ = "detail-summary")>(
                div_<>(small<>{"Nomor transaksi"}, strong<>{escape_html(transaction.transaction_number)}),
                div_<>(small<>{"Tanggal"}, strong<>{escape_html(transaction.transaction_date)}),
                div_<>(small<>{"Pelanggan"}, strong<>{escape_html(transaction.customer_name)}),
                div_<>(small<>{"Nilai saat ini"}, strong<>{format_idr(transaction.total)})
            )),
            std::move(step_panel)
        );

        return content;
    }
} // namespace ile::html

auto ile::html::TransactionDetail(
    const Employee &employee, const Branch &branch, const TransactionRecord &transaction, const std::vector<CatalogItem> &catalog
) -> std::string {
    return TransactionDetail(employee, branch, transaction, catalog, "customer");
}

auto ile::html::TransactionDetail(
    const Employee                 &employee,
    const Branch                   &branch,
    const TransactionRecord        &transaction,
    const std::vector<CatalogItem> &catalog,
    std::string_view                step
) -> std::string {
    const auto content =
        div_<>(id = "transaction-detail-content", transaction_detail_content(employee, branch, transaction, catalog, step));
    return App(Page::Transactions, employee, branch, content);
}

auto ile::html::TransactionDetailPartial(
    const Employee &employee, const Branch &branch, const TransactionRecord &transaction, const std::vector<CatalogItem> &catalog
) -> std::string {
    return TransactionDetailPartial(employee, branch, transaction, catalog, "customer");
}

auto ile::html::TransactionDetailPartial(
    const Employee                 &employee,
    const Branch                   &branch,
    const TransactionRecord        &transaction,
    const std::vector<CatalogItem> &catalog,
    std::string_view                step
) -> std::string {
    return hx_partial<(id = "transaction-detail-content")>{
        transaction_detail_content(employee, branch, transaction, catalog, step)
    };
}

auto ile::html::Presentation(const Employee &employee, const Branch &branch, const std::vector<TransactionListItem> &transactions)
    -> std::string {
    std::string rows;
    for (const auto &transaction : transactions) {
        const auto presentation_url = presentation_page_url(transaction.id);
        const auto branch_cell = employee.role == Role::Management ? td<>{escape_html(transaction.branch_name)} : std::string{};
        rows += tr<>(
            td<>(a<>((href = presentation_url), escape_html(transaction.transaction_number))),
            td<>{escape_html(transaction.customer_name)},
            branch_cell,
            td<>{transaction_type_name(transaction.type)},
            td<>{escape_html(transaction.transaction_date)},
            td<>{transaction_status_badge(transaction.status)},
            td<(class_ = "num")>{format_idr(transaction.total)},
            td<>(a<>((class_ = "btn primary sm"), (href = presentation_url), "Tampilkan"))
        );
    }

    std::string table_body = std::move(rows);
    if (transactions.empty()) {
        table_body = tr<>(td<>(
            colspan = employee.role == Role::Management ? std::string("8") : std::string("7"),
            div_<(class_ = "empty compact-empty")>(
                span<(class_ = "icon")>{"◇"},
                h4<>{"Belum ada hasil untuk ditampilkan"},
                p<>{"Transaksi yang sudah dikirim akan muncul di daftar ini."}
            )
        ));
    }
    const std::string branch_heading = employee.role == Role::Management ? std::string(th<>{"Cabang"}) : std::string{};

    const auto content = div_<>(
        div_<(class_ = "page-title-row")>(div_<>(
            span<(class_ = "eyebrow")>{"UNTUK PELANGGAN"},
            h2<(class_ = "page-heading")>{"Presentasi hasil"},
            p<(class_ = "page-lead")>{
                employee.role == Role::Management
                    ? "Pilih hasil transaksi dari seluruh cabang untuk ditampilkan."
                    : "Pilih transaksi cabang " + escape_html(branch.name) + " untuk ditampilkan kepada pelanggan."
            }
        )),
        section<(class_ = "card transaction-panel")>(
            div_<(class_ = "card-head")>(
                div_<>(h3<>{"Siap ditampilkan"}, p<(class_ = "muted")>{"Transaksi yang sudah dikirim atau diselesaikan"})
            ),
            div_<(class_ = "table-wrap transaction-table-wrap")>(table<(class_ = "tbl transaction-table")>(
                thead<>(tr<>(
                    th<>{"Nomor"},
                    th<>{"Pelanggan"},
                    branch_heading,
                    th<>{"Jenis"},
                    th<>{"Tanggal"},
                    th<>{"Status"},
                    th<(class_ = "num")>{"Nilai"},
                    th<>{""}
                )),
                tbody<>{std::move(table_body)}
            ))
        )
    );

    return App(Page::Presentation, employee, branch, content);
}

auto ile::html::CustomerPresentation(const TransactionRecord &transaction) -> std::string {
    std::string measurements;
    for (const auto &item : transaction.items) {
        measurements += article<(class_ = "customer-measurement-card")>(
            div_<(class_ = "customer-measurement-heading")>(
                div_<>(
                    span<(class_ = "eyebrow")>{"ITEM " + std::to_string(item.id)},
                    h2<>{escape_html(item.name)},
                    p<>{escape_html(item.variant)}
                ),
                strong<(class_ = "customer-line-total")>{format_idr(item.subtotal)}
            ),
            div_<(class_ = "customer-measurement-facts")>(
                div_<>(small<>{"Berat"}, strong<>{weight_grams(item.weight_mg) + " g"}),
                div_<>(small<>{"Kadar"}, strong<>{format_purity(item.purity)}),
                div_<>(small<>{"Kondisi"}, strong<>{condition_name(item.condition)})
            ),
            item.appraisal_notes.empty() ? std::string{}
                                         : p<(class_ = "customer-appraisal-note")>{escape_html(item.appraisal_notes)},
            render_measurement_photos(item)
        );
    }

    if (measurements.empty()) {
        measurements = div_<(class_ = "customer-no-measurements")>(span<>{"Belum ada rincian pengukuran untuk transaksi ini."});
    }

    const auto payment_message = transaction.status == TransactionStatus::Completed ? "Pembayaran telah diterima"
                                 : transaction.paid_amount > 0                      ? "Pembayaran sebagian telah diterima"
                                                                                    : "Pembayaran belum dicatat";
    const auto content         = div_<(class_ = "presentation customer-presentation")>(
        header<(class_ = "pres-top customer-pres-top")>(
            b<>{"ILE"}, span<>{"HASIL TRANSAKSI"}, span<(class_ = "bar")>{}, span<>{escape_html(transaction.transaction_number)}
        ),
        main_<(class_ = "customer-pres-main")>(
            div_<(class_ = "customer-pres-intro")>(
                span<(class_ = "eyebrow")>{"RINGKASAN PEMERIKSAAN"},
                h1<>{"Hasil untuk " + escape_html(transaction.customer_name)},
                p<>{transaction_type_name(transaction.type) + " · " + escape_html(transaction.branch_name) + " · " +
                    escape_html(transaction.transaction_date)}
            ),
            section<(class_ = "customer-pres-total")>(
                div_<>(small<>{"TOTAL TRANSAKSI"}, strong<>{format_idr(transaction.total)}),
                span<(class_ = "customer-pres-payment")>{payment_message}
            ),
            div_<(class_ = "customer-result-grid")>(
                section<(class_ = "customer-results")>(
                    div_<(class_ = "customer-section-heading")>(
                        div_<>(span<(class_ = "eyebrow")>{"RINCIAN"}, h2<>{"Hasil pengukuran"}),
                        span<>{std::to_string(transaction.items.size()) + (transaction.items.size() == 1 ? " item" : " item")}
                    ),
                    div_<(class_ = "customer-measurement-list")>{std::move(measurements)}
                ),
                aside<(class_ = "customer-pres-summary")>(
                    span<(class_ = "eyebrow")>{"RINGKASAN BIAYA"},
                    div_<(class_ = "customer-summary-row")>(span<>{"Subtotal"}, strong<>{format_idr(transaction.subtotal)}),
                    div_<(class_ = "customer-summary-row")>(span<>{"Penyesuaian"}, strong<>{format_idr(transaction.discount)}),
                    div_<(class_ = "customer-summary-total")>(span<>{"Total"}, strong<>{format_idr(transaction.total)}),
                    p<>{"Simpan nomor transaksi ini untuk referensi Anda."}
                )
            )
        ),
        footer<(class_ = "customer-pres-footer")>(
            span<>{"Terima kasih telah mempercayakan pemeriksaan kepada ILE."},
            span<>{"Informasi ini merujuk pada hasil yang tercatat untuk transaksi ini."}
        ),
        div_<(id = "toast-host", class_ = "toast-host", aria_live = "polite")>{}
    );

    return Index(content);
}
