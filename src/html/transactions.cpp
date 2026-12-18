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

static auto presentation_page_url(long long transaction_id) -> std::string {
    return "presentation?id=" + std::to_string(transaction_id);
}

static auto transaction_type_name(ile::TransactionType type) -> std::string {
    return type == ile::TransactionType::Purchase ? "Pembelian" : "Penjualan";
}

static auto transaction_status_name(ile::TransactionStatus status) -> std::string {
    switch (status) {
    case ile::TransactionStatus::Draft: return "Draf";
    case ile::TransactionStatus::Pending: return "Menunggu pembayaran";
    case ile::TransactionStatus::Completed: return "Selesai";
    case ile::TransactionStatus::Cancelled: return "Dibatalkan";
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

static auto render_measurement_photos(const ile::TransactionLineItem &item) -> std::string {
    std::string photos;
    const auto  append_photo = [&](std::string_view path, std::string_view label) {
        if (path.empty())
            return;
        photos += article<(class_ = "transaction-photo")>(
            img<>(src = escape_html(path), alt = escape_html(label), loading = "lazy"), p<>{escape_html(label)}
        );
    };
    append_photo(item.jewelry_photo, "Foto perhiasan");
    append_photo(item.scale_photo, "Foto hasil timbangan");
    append_photo(item.xrf_photo, "Foto hasil XRF");

    if (photos.empty())
        return p<(class_ = "transaction-photo-empty")>{"Belum ada foto pengukuran untuk item ini."};

    return div_<(class_ = "photos-grid transaction-photos")>{std::move(photos)};
}

static auto format_purity(double purity) -> std::string {
    std::ostringstream output;
    output << std::fixed << std::setprecision(1) << purity * 100.0;
    return output.str() + "%";
}

auto ile::html::form_field(std::string label, std::string control) -> std::string {
    return mup::html::label<(class_ = "field")>(span<(class_ = "lbl")>{std::move(label)}, std::move(control));
}

auto ile::html::form_hidden(std::string field_name, std::string field_value) -> std::string {
    return input<>(type = "hidden", name = std::move(field_name), value = escape_html(field_value));
}

auto ile::html::transaction_status_badge(TransactionStatus status) -> std::string {
    const std::string tone = status == TransactionStatus::Draft       ? "gray"
                             : status == TransactionStatus::Pending   ? "amber"
                             : status == TransactionStatus::Completed ? "green"
                                                                      : "red";
    return span<>(class_ = "badge " + tone, span<(class_ = "dot")>{}, transaction_status_name(status));
}

// Requires a POST handler for creating a transaction draft from the form on this page.
auto ile::html::Transactions(const Employee &employee, const Branch &branch, const std::vector<TransactionListItem> &transactions)
    -> std::string {
    std::string rows;
    long long   drafts = 0, pending = 0, completed = 0;
    for (const auto &transaction : transactions) {
        drafts += transaction.status == TransactionStatus::Draft;
        pending += transaction.status == TransactionStatus::Pending;
        completed += transaction.status == TransactionStatus::Completed;
        const auto  transaction_url = transaction_page_url(transaction.id);
        const auto  branch_cell = employee.role == Role::Management ? td<>{escape_html(transaction.branch_name)} : std::string{};
        std::string status_cell = transaction_status_badge(transaction.status);
        if (transaction.status == TransactionStatus::Draft) {
            status_cell += small<(class_ = "transaction-progress-meta")>{
                transaction.current_step == 3 ? "Siap ditinjau" : "Pengukuran & foto"
            };
        }
        rows += tr<>(
            td<>(a<>((href = transaction_url), escape_html(transaction.transaction_number))),
            td<>{escape_html(transaction.customer_name)},
            branch_cell,
            td<>{transaction_type_name(transaction.type)},
            td<>{escape_html(transaction.transaction_date)},
            td<>{std::move(status_cell)},
            td<(class_ = "num")>{format_idr(transaction.total)},
            td<>(a<>((class_ = "btn secondary sm"), (href = transaction_url), "Buka"))
        );
    }

    const bool  may_create = employee.role == Role::BranchStaff || employee.role == Role::BranchLeader;
    std::string create_link;
    if (may_create)
        create_link = a<(class_ = "btn primary", href = "#new-transaction")>{"＋ Transaksi baru"};
    std::string create_panel;
    if (may_create) {
        create_panel = section<(id = "new-transaction", class_ = "card pad transaction-create-panel")>(
            div_<(class_ = "transaction-panel-heading")>(
                span<(class_ = "eyebrow")>{"MULAI DARI SINI"},
                h3<>{"Buat transaksi baru"},
                p<>{"Simpan detail pelanggan terlebih dahulu. Pengukuran dan foto dapat ditambahkan setelahnya."}
            ),
            form<(class_ = "transaction-create-form", action = "transactions", method = "post", hx_post = "transactions")>(
                form_hidden("action", "create"),
                form_field(
                    "Nama pelanggan",
                    input<(
                        class_    = "input",
                        type      = "text",
                        name      = "customer_name",
                        maxlength = "160",
                        required,
                        placeholder = "Nama sesuai identitas atau panggilan"
                    )>
                ),
                form_field(
                    "ID pelanggan (opsional)",
                    input<(class_ = "input", type = "number", name = "customer_id", min = "0", value = "0")>
                ),
                form_field(
                    "Jenis transaksi",
                    mup::html::select<(class_ = "select", name = "type")>(
                        option<(value = "0")>{"Pembelian dari pelanggan"}, option<(value = "1")>{"Penjualan kepada pelanggan"}
                    )
                ),
                button<(class_ = "btn primary", type = "submit")>{"Buat draf & lanjutkan"}
            )
        );
    }

    std::string table_body;
    if (transactions.empty()) {
        table_body = tr<>(td<>(
            colspan = employee.role == Role::Management ? std::string("8") : std::string("7"),
            div_<(class_ = "empty compact-empty")>(
                span<(class_ = "icon")>{"◆"},
                h4<>{"Belum ada transaksi"},
                p<>{"Transaksi yang dibuat oleh cabang akan muncul di sini."}
            )
        ));
    } else {
        table_body = std::move(rows);
    }
    const std::string branch_heading = employee.role == Role::Management ? std::string(th<>{"Cabang"}) : std::string{};

    const auto content = div_<>(
        div_<(class_ = "page-title-row")>(
            div_<>(
                span<(class_ = "eyebrow")>{"OPERASIONAL CABANG"},
                h2<(class_ = "page-heading")>{"Transaksi"},
                p<(class_ = "page-lead")>{
                    employee.role == Role::Management
                        ? "Tinjau progres transaksi di seluruh cabang."
                        : "Buat draf, lanjutkan pengukuran, dan tinjau transaksi cabang " + escape_html(branch.name) + "."
                }
            ),
            std::move(create_link)
        ),

        div_<(class_ = "grid stats-3 transaction-overview-stats")>(
            div_<(class_ = "stat-card")>(span<(class_ = "k")>{"Draf"}, strong<(class_ = "v")>{std::to_string(drafts)}),
            div_<(class_ = "stat-card gold")>(
                span<(class_ = "k")>{"Menunggu pembayaran"}, strong<(class_ = "v")>{std::to_string(pending)}
            ),
            div_<(class_ = "stat-card")>(span<(class_ = "k")>{"Selesai"}, strong<(class_ = "v")>{std::to_string(completed)})
        ),

        create_panel,

        section<(class_ = "card transaction-panel")>(
            div_<(class_ = "card-head transaction-list-head")>(div_<>(
                h3<>{"Daftar transaksi"},
                p<(class_ = "muted")>{
                    employee.role == Role::Management ? "Konsolidasi seluruh cabang" : "Semua transaksi di cabang aktif"
                }
            )),
            div_<(class_ = "table-wrap transaction-table-wrap")>(table<(class_ = "tbl transaction-table")>(
                thead<>(tr<>(
                    th<>{"Nomor"},
                    th<>{"Pelanggan"},
                    branch_heading,
                    th<>{"Jenis"},
                    th<>{"Dibuat"},
                    th<>{"Status"},
                    th<(class_ = "num")>{"Nilai"},
                    th<>{""}
                )),
                tbody<>{std::move(table_body)}
            ))
        )
    );

    return App(Page::Transactions, employee, branch, content);
}

// Requires POST handlers for customer edits, measurement changes, photo uploads, review, payment, and cancellation.
auto ile::html::TransactionDetail(
    const Employee &employee, const Branch &branch, const TransactionRecord &transaction, const std::vector<CatalogItem> &catalog
) -> std::string {
    const auto  transaction_path = transaction_page_url(transaction.id);
    const bool  is_draft         = transaction.status == TransactionStatus::Draft;
    const bool  can_manage       = employee.role == Role::BranchStaff || employee.role == Role::BranchLeader;
    const bool  can_edit         = is_draft && transaction.current_step == 2 && can_manage;
    std::string item_cards;

    for (const auto &item : transaction.items) {
        std::string remove_button;
        std::string measurement_editor;
        if (can_edit) {
            remove_button = form<>(
                class_  = "inline-form",
                action  = transaction_path,
                method  = "post",
                hx_post = transaction_path,
                form_hidden("action", "remove-item"),
                form_hidden("item_id", std::to_string(item.id)),
                button<(class_ = "btn danger ghost sm", type = "submit")>{"Hapus item"}
            );
            measurement_editor = details<(class_ = "transaction-edit-details")>(
                summary<>{"Ubah hasil pengukuran"},
                form<>(
                    class_  = "form-grid transaction-item-edit-form",
                    action  = transaction_path,
                    method  = "post",
                    hx_post = transaction_path,
                    form_hidden("action", "update-item"),
                    form_hidden("item_id", std::to_string(item.id)),
                    form_field(
                        "Berat (gram)",
                        input<>(
                            type   = "number",
                            name   = "weight_grams",
                            class_ = "input",
                            min    = "0.001",
                            step   = "0.001",
                            value  = weight_grams(item.weight_mg),
                            required
                        )
                    ),
                    form_field(
                        "Kadar terukur (%)",
                        input<>(
                            type   = "number",
                            name   = "purity_percent",
                            class_ = "input",
                            min    = "0.1",
                            max    = "100",
                            step   = "0.1",
                            value  = std::to_string(item.purity * 100.0),
                            required
                        )
                    ),
                    form_field(
                        "Kondisi",
                        mup::html::select<>(
                            name   = "condition",
                            class_ = "select",
                            option<>((value = "0"), selected = (item.condition == ItemCondition::Standard), "Standar"),
                            option<>((value = "1"), selected = (item.condition == ItemCondition::Good), "Baik"),
                            option<>((value = "2"), selected = (item.condition == ItemCondition::Excellent), "Sangat baik"),
                            option<>((value = "3"), selected = (item.condition == ItemCondition::Damaged), "Rusak"),
                            option<>((value = "4"), selected = (item.condition == ItemCondition::Incomplete), "Tidak lengkap")
                        )
                    ),
                    form_field(
                        "Nilai hasil taksiran (Rp)",
                        input<>(
                            type   = "number",
                            name   = "subtotal",
                            class_ = "input",
                            min    = "1",
                            step   = "1000",
                            value  = std::to_string(item.subtotal),
                            required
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
                div_<>(small<>{"Berat"}, strong<>{weight_grams(item.weight_mg) + " g"}),
                div_<>(small<>{"Kadar"}, strong<>{format_purity(item.purity)}),
                div_<>(small<>{"Kondisi"}, strong<>{condition_name(item.condition)}),
                div_<>(small<>{"Nilai taksiran"}, strong<>{format_idr(item.subtotal)})
            ),
            item.appraisal_notes.empty() ? std::string{}
                                         : p<(class_ = "transaction-appraisal-note")>{escape_html(item.appraisal_notes)},
            render_measurement_photos(item),
            std::move(measurement_editor)
        );
    }

    if (transaction.items.empty() && item_cards.empty())
        item_cards = div_<(class_ = "empty compact-empty")>(
            span<(class_ = "icon")>{"◇"},
            h4<>{"Belum ada hasil pengukuran"},
            p<>{"Tambahkan setidaknya satu item sebelum mengirim transaksi untuk ditinjau."}
        );

    std::string catalog_options;
    for (const auto &item : catalog) {
        catalog_options += option<>(
            value = std::to_string(item.id), escape_html(item.name + (item.variant.empty() ? "" : " · " + item.variant))
        );
    }

    std::string image_item_options = option<>((value = "0"), "Foto umum untuk transaksi");
    for (const auto &item : transaction.items) {
        image_item_options += option<>(
            value = std::to_string(item.id), escape_html(item.name + (item.variant.empty() ? "" : " · " + item.variant))
        );
    }

    std::string stepper    = "<div class=\"stepper\">";
    const auto  step_label = [&](int number, std::string label) {
        const bool        done    = transaction.status == TransactionStatus::Pending ||
                                    transaction.status == TransactionStatus::Completed || transaction.current_step > number;
        const bool        current = transaction.status == TransactionStatus::Draft && transaction.current_step == number;
        const std::string state   = done ? " done" : current ? " current" : "";
        stepper += div_<>(class_ = "step" + state, span<(class_ = "idx")>{std::to_string(number)}, std::move(label));
    };
    step_label(1, "Data pelanggan");
    step_label(2, "Pengukuran & foto");
    step_label(3, "Tinjau & kirim");
    stepper += "</div>";

    std::string progress_panel;
    if (transaction.status == TransactionStatus::Draft && transaction.current_step == 2 && can_manage) {
        const auto customer_form = details<(class_ = "transaction-edit-details")>(
            summary<>{"Ubah data pelanggan"},
            form<>(
                class_  = "form-grid transaction-customer-form",
                action  = transaction_path,
                method  = "post",
                hx_post = transaction_path,
                form_hidden("action", "update-customer"),
                form_field(
                    "Nama pelanggan",
                    input<>(
                        type      = "text",
                        name      = "customer_name",
                        value     = escape_html(transaction.customer_name),
                        maxlength = "160",
                        required
                    )
                ),
                form_field(
                    "ID pelanggan (opsional)",
                    input<>(type = "number", name = "customer_id", value = std::to_string(transaction.customer_id), min = "0")
                ),
                form_field(
                    "Jenis transaksi",
                    mup::html::select<>(
                        name   = "type",
                        class_ = "select",
                        option<>((value = "0"), selected = (transaction.type == TransactionType::Purchase), "Pembelian"),
                        option<>((value = "1"), selected = (transaction.type == TransactionType::Sale), "Penjualan")
                    )
                ),
                button<(class_ = "btn secondary", type = "submit")>{"Simpan perubahan"}
            )
        );

        const auto measurement_form = form<(class_ = "transaction-form")>(
            (action = transaction_path, method = "post", hx_post = transaction_path),
            form_hidden("action", "add-item"),
            div_<(class_ = "form-section-head")>(
                span<(class_ = "form-section-number")>{"1"},
                div_<>(
                    h3<>{"Catat hasil pengukuran"},
                    p<(class_ = "muted")>{"Simpan berat, kadar, kondisi, dan nilai untuk setiap item."}
                )
            ),
            div_<(class_ = "form-grid")>(
                form_field(
                    "Produk", mup::html::select<>(name = "item_id", class_ = "select", required, std::move(catalog_options))
                ),
                form_field(
                    "Berat (gram)",
                    input<>(
                        type   = "number",
                        name   = "weight_grams",
                        class_ = "input",
                        min    = "0.001",
                        step   = "0.001",
                        required,
                        placeholder = "Contoh: 10.250"
                    )
                ),
                form_field(
                    "Kadar terukur (%)",
                    input<>(
                        type   = "number",
                        name   = "purity_percent",
                        class_ = "input",
                        min    = "0.1",
                        max    = "100",
                        step   = "0.1",
                        required,
                        placeholder = "Contoh: 91.6"
                    )
                ),
                form_field(
                    "Kondisi",
                    mup::html::select<>(
                        name   = "condition",
                        class_ = "select",
                        option<(value = "0")>{"Standar"},
                        option<(value = "1")>{"Baik"},
                        option<(value = "2")>{"Sangat baik"},
                        option<(value = "3")>{"Rusak"},
                        option<(value = "4")>{"Tidak lengkap"}
                    )
                ),
                form_field(
                    "Nilai hasil taksiran (Rp)",
                    input<>(
                        type   = "number",
                        name   = "subtotal",
                        class_ = "input",
                        min    = "1",
                        step   = "1000",
                        required,
                        placeholder = "Masukkan nilai hasil pengukuran"
                    )
                ),
                form_field(
                    "Catatan pengukuran",
                    textarea<(
                        class_      = "input",
                        name        = "appraisal_notes",
                        rows        = "3",
                        maxlength   = "1000",
                        placeholder = "Catatan untuk staf cabang"
                    )>{}
                )
            ),
            button<(class_ = "btn primary", type = "submit")>{"Simpan hasil pengukuran"}
        );

        const auto upload_form = form<>(
            class_      = "transaction-upload-form",
            action      = transaction_path,
            method      = "post",
            hx_post     = transaction_path,
            hx_encoding = "multipart/form-data",
            enctype     = "multipart/form-data",
            form_hidden("action", "upload-photo"),
            form_field(
                "Tautkan foto ke item", mup::html::select<>(name = "item_id", class_ = "select", std::move(image_item_options))
            ),
            form_field(
                "Jenis foto",
                mup::html::select<>(
                    name   = "photo_kind",
                    class_ = "select",
                    option<(value = "0")>{"Foto perhiasan"},
                    option<(value = "1")>{"Foto hasil timbangan"},
                    option<(value = "2")>{"Foto hasil XRF"}
                )
            ),
            form_field(
                "Foto hasil pengukuran",
                input<>(
                    type   = "file",
                    name   = "image",
                    class_ = "input",
                    accept = "image/jpeg,image/png,image/webp,image/heic,image/heif,.jpg,.jpeg,.png,.webp,.heic,.heif",
                    required
                )
            ),
            button<(class_ = "btn secondary", type = "submit")>{"Unggah foto"}
        );

        progress_panel = div_<(class_ = "grid two transaction-stage-grid")>(
            section<(class_ = "card pad")>(customer_form, div_<(class_ = "divider")>{}, measurement_form),
            section<(class_ = "card pad")>(
                div_<(class_ = "transaction-panel-heading")>(
                    span<(class_ = "eyebrow")>{"BUKTI VISUAL"},
                    h3<>{"Foto pengukuran"},
                    p<>{"Unggah foto perhiasan, timbangan, atau XRF. Mengunggah ulang jenis foto yang sama akan menggantinya."}
                ),
                upload_form,
                div_<(class_ = "transaction-photo-list")>{std::move(item_cards)},
                form<>(
                    class_  = "form-actions transaction-continue",
                    action  = transaction_path,
                    method  = "post",
                    hx_post = transaction_path,
                    form_hidden("action", "review"),
                    button<(class_ = "btn primary", type = "submit")>{"Lanjut ke tinjauan →"}
                )
            )
        );
    } else if (transaction.status == TransactionStatus::Draft && transaction.current_step == 2) {
        progress_panel = section<(class_ = "card pad")>(
            div_<(class_ = "transaction-panel-heading")>(
                span<(class_ = "eyebrow")>{"DRAF CABANG"},
                h3<>{"Pengukuran sedang berlangsung"},
                p<>{"Anda memiliki akses tinjau. Perubahan hanya dapat dilakukan oleh staf cabang."}
            ),
            div_<(class_ = "transaction-measurement-list")>{std::move(item_cards)}
        );
    } else if (transaction.status == TransactionStatus::Draft && transaction.current_step == 3) {
        std::string review_actions;
        if (can_manage) {
            review_actions = div_<(class_ = "form-actions")>(
                form<>(
                    action  = transaction_path,
                    method  = "post",
                    hx_post = transaction_path,
                    form_hidden("action", "measurements"),
                    button<(class_ = "btn secondary", type = "submit")>{"← Kembali ke pengukuran"}
                ),
                form<>(
                    action  = transaction_path,
                    method  = "post",
                    hx_post = transaction_path,
                    form_hidden("action", "submit"),
                    button<(class_ = "btn primary", type = "submit")>{"Kirim untuk pembayaran"}
                )
            );
        }
        progress_panel = section<(class_ = "card pad transaction-review")>(
            div_<(class_ = "transaction-panel-heading")>(
                span<(class_ = "eyebrow")>{"LANGKAH TERAKHIR"},
                h3<>{"Tinjau sebelum mengirim"},
                p<>{"Pastikan data pelanggan, hasil pengukuran, dan foto sudah benar."}
            ),
            div_<(class_ = "detail-summary")>(
                div_<>(small<>{"Pelanggan"}, strong<>{escape_html(transaction.customer_name)}),
                div_<>(small<>{"Jenis"}, strong<>{transaction_type_name(transaction.type)}),
                div_<>(small<>{"Jumlah item"}, strong<>{std::to_string(transaction.items.size())}),
                div_<>(small<>{"Total taksiran"}, strong<>{format_idr(transaction.total)})
            ),
            div_<(class_ = "transaction-measurement-list")>{std::move(item_cards)},
            std::move(review_actions)
        );
    } else if (transaction.status == TransactionStatus::Pending) {
        const auto  outstanding = std::max(0LL, transaction.total - transaction.paid_amount);
        std::string payment_form;
        if (can_manage) {
            payment_form = form<>(
                class_  = "form-grid transaction-payment-form",
                action  = transaction_path,
                method  = "post",
                hx_post = transaction_path,
                form_hidden("action", "payment"),
                form_field(
                    "Metode pembayaran",
                    mup::html::select<>(
                        name   = "method",
                        class_ = "select",
                        option<(value = "0")>{"Tunai"},
                        option<(value = "1")>{"Transfer bank"},
                        option<(value = "2")>{"Lainnya"}
                    )
                ),
                form_field(
                    "Jumlah diterima (Rp)",
                    input<>(
                        type   = "number",
                        name   = "amount",
                        class_ = "input",
                        min    = "1",
                        max    = std::to_string(outstanding),
                        step   = "1000",
                        value  = std::to_string(outstanding),
                        required
                    )
                ),
                button<(class_ = "btn primary", type = "submit")>{"Catat pembayaran"}
            );
        } else {
            payment_form = p<>{"Pembayaran dapat dicatat oleh staf cabang."};
        }
        progress_panel = section<(class_ = "card pad transaction-payment-panel")>(
            div_<(class_ = "transaction-panel-heading")>(
                span<(class_ = "eyebrow")>{"MENUNGGU PEMBAYARAN"},
                h3<>{"Transaksi siap diselesaikan"},
                p<>{"Catat pembayaran yang diterima. Pembayaran sebagian dapat dilanjutkan nanti."}
            ),
            div_<(class_ = "detail-summary")>(
                div_<>(small<>{"Total"}, strong<>{format_idr(transaction.total)}),
                div_<>(small<>{"Sudah dibayar"}, strong<>{format_idr(transaction.paid_amount)}),
                div_<>(small<>{"Sisa pembayaran"}, strong<>{format_idr(outstanding)})
            ),
            std::move(payment_form)
        );
    } else if (transaction.status == TransactionStatus::Completed) {
        const auto presentation_url = presentation_page_url(transaction.id);
        progress_panel              = section<(class_ = "card pad transaction-complete-panel")>(
            div_<(class_ = "success-hero")>(
                div_<(class_ = "mark")>{"✓"},
                h3<>{"Transaksi selesai"},
                p<>{"Hasil dapat ditampilkan kepada pelanggan kapan saja."}
            ),
            a<>((class_ = "btn primary"), (href = presentation_url), "Buka tampilan pelanggan")
        );
    } else if (transaction.status == TransactionStatus::Cancelled) {
        progress_panel = section<(class_ = "card pad")>(div_<(class_ = "empty")>(
            span<(class_ = "icon")>{"×"}, h3<>{"Transaksi dibatalkan"}, p<>{"Draf ini tidak dapat dilanjutkan."}
        ));
    }

    std::string present_link;
    if (transaction.status == TransactionStatus::Pending || transaction.status == TransactionStatus::Completed) {
        const auto presentation_url = presentation_page_url(transaction.id);
        present_link                = a<>((class_ = "btn secondary"), (href = presentation_url), "Lihat hasil pelanggan");
    }

    std::string cancel_form;
    if (can_manage && (is_draft || (transaction.status == TransactionStatus::Pending && transaction.paid_amount == 0))) {
        cancel_form = form<>(
            class_  = "inline-form",
            action  = transaction_path,
            method  = "post",
            hx_post = transaction_path,
            form_hidden("action", "cancel"),
            button<(class_ = "btn danger ghost sm", type = "submit")>{"Batalkan"}
        );
    }

    const auto content = div_<>(
        div_<(class_ = "page-title-row")>(
            div_<>(
                a<(class_ = "back-link", href = "transactions")>{"← Semua transaksi"},
                span<(class_ = "eyebrow")>{escape_html(transaction.transaction_number)},
                h2<(class_ = "page-heading")>{escape_html(transaction.customer_name)},
                p<(class_ = "page-lead")>{transaction_type_name(transaction.type) + " · " + escape_html(transaction.branch_name)}
            ),
            div_<(class_ = "action-row")>(
                transaction_status_badge(transaction.status), std::move(present_link), std::move(cancel_form)
            )
        ),
        stepper,
        section<(class_ = "card pad transaction-overview-card")>(div_<(class_ = "detail-summary")>(
            div_<>(small<>{"Nomor transaksi"}, strong<>{escape_html(transaction.transaction_number)}),
            div_<>(small<>{"Tanggal"}, strong<>{escape_html(transaction.transaction_date)}),
            div_<>(small<>{"Pelanggan"}, strong<>{escape_html(transaction.customer_name)}),
            div_<>(small<>{"Nilai saat ini"}, strong<>{format_idr(transaction.total)})
        )),
        progress_panel
    );

    return App(Page::Transactions, employee, branch, content);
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
