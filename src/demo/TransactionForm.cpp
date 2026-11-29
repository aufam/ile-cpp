#include <mup/html.h>

#include <string>

std::string StatusBadge(std::string label, std::string tone);
std::string AppShell(
    std::string currentPage,
    std::string pageTitle,
    std::string subtitle,
    std::string pageContent,
    std::string currentRole = "Branch Staff"
);

// GET demo/transactions/new
std::string TransactionForm(std::string currentRole) {
    using namespace mup::html;

    auto content = div_<>(
        a<(class_    = "back-link",
           href      = "demo/transactions",
           hx_get    = "demo/transactions",
           hx_target = "#app-shell",
           hx_swap   = "outerHTML")>{"← Kembali ke transaksi"},
        div_<(class_ = "new-tx-wrap")>(
            div_<(class_ = "page-title-row form-title-row")>(
                div_<>(
                    span<(class_ = "eyebrow")>{"TRANSAKSI CABANG"},
                    h2<(class_ = "page-heading")>{"Transaksi baru"},
                    p<(class_ = "page-lead")>{"Catat transaksi emas pelanggan dengan detail yang lengkap."}
                ),
                StatusBadge("Draft baru", "gray")
            ),
            div_<(class_ = "stepper")>(
                div_<(class_ = "step done")>(span<(class_ = "idx")>{"✓"}, "Pelanggan"),
                div_<(class_ = "step current")>(span<(class_ = "idx")>{"2"}, "Detail emas"),
                div_<(class_ = "step")>(span<(class_ = "idx")>{"3"}, "Pembayaran")
            ),
            form<>(
                (class_          = "card pad appraise-form transaction-form",
                 hx_post         = "demo/transactions",
                 hx_target       = "#page-content",
                 hx_swap         = "innerHTML",
                 hx_indicator    = "#tx-save-loading",
                 hx_disabled_elt = "find button[type='submit']"),
                div_<(class_ = "form-section-head")>(
                    span<(class_ = "form-section-number")>{"01"},
                    div_<>(h3<>{"Informasi pelanggan"}, p<(class_ = "muted")>{"Data kontak untuk bukti transaksi"})
                ),
                div_<(class_ = "form-grid")>(
                    div_<(class_ = "field")>(
                        label<(for_ = "customer-name")>{"Nama lengkap"},
                        input<(
                            id     = "customer-name",
                            class_ = "input",
                            type   = "text",
                            name_  = "customer_name",
                            value  = "Siti Nurhaliza",
                            required,
                            placeholder = "Nama sesuai identitas"
                        )>
                    ),
                    div_<(class_ = "field")>(
                        label<(for_ = "customer-phone")>{"Nomor telepon"},
                        input<(
                            id     = "customer-phone",
                            class_ = "input",
                            type   = "tel",
                            name_  = "customer_phone",
                            value  = "0812 3456 4821",
                            required,
                            placeholder = "08xx xxxx xxxx"
                        )>
                    ),
                    div_<(class_ = "field")>(
                        label<(for_ = "customer-id")>{"Nomor identitas"},
                        input<(
                            id          = "customer-id",
                            class_      = "input",
                            type        = "text",
                            name_       = "customer_identity",
                            placeholder = "Opsional untuk verifikasi"
                        )>
                    )
                ),
                div_<(class_ = "divider")>{},
                div_<(class_ = "form-section-head")>(
                    span<(class_ = "form-section-number gold-number")>{"02"},
                    div_<>(h3<>{"Detail transaksi"}, p<(class_ = "muted")>{"Pilih jenis transaksi dan masukkan berat emas"})
                ),
                div_<(class_ = "field form-field-gap")>(
                    label<(for_ = "transaction-type")>{"Jenis transaksi"},
                    select_<(id = "transaction-type", class_ = "select", name_ = "transaction_type", required)>(
                        option<(value = "sell", selected)>{"Penjualan emas"},
                        option<(value = "buyback")>{"Buyback / pembelian kembali"},
                        option<(value = "bar")>{"Emas batangan"}
                    )
                ),
                div_<(class_ = "field form-field-gap")>(
                    span<(class_ = "lbl")>{"Pilih kadar emas"},
                    div_<(class_ = "karat-grid")>(
                        button<(
                            class_    = "karat-btn",
                            type      = "button",
                            hx_get    = "demo/transactions/rate/18k",
                            hx_target = "#gold-price",
                            hx_swap   = "outerHTML"
                        )>{"18K", small<>{"75% murni"}},
                        button<(
                            class_    = "karat-btn",
                            type      = "button",
                            hx_get    = "demo/transactions/rate/22k",
                            hx_target = "#gold-price",
                            hx_swap   = "outerHTML"
                        )>{"22K", small<>{"91,6% murni"}},
                        button<(
                            class_    = "karat-btn sel",
                            type      = "button",
                            hx_get    = "demo/transactions/rate/24k",
                            hx_target = "#gold-price",
                            hx_swap   = "outerHTML"
                        )>{"24K", small<>{"99,9% murni"}},
                        button<(
                            class_    = "karat-btn",
                            type      = "button",
                            hx_get    = "demo/transactions/rate/999",
                            hx_target = "#gold-price",
                            hx_swap   = "outerHTML"
                        )>{"999", small<>{"Emas batangan"}}
                    )
                ),
                div_<(class_ = "price-row-inputs form-field-gap")>(
                    div_<(class_ = "field")>(
                        label<(for_ = "gold-weight")>{"Berat emas (gram)"},
                        input<(
                            id     = "gold-weight",
                            class_ = "input",
                            type   = "number",
                            name_  = "weight",
                            min    = "0.01",
                            step   = "0.01",
                            value  = "8.25",
                            required
                        )>
                    ),
                    div_<(class_ = "field")>(
                        label<(for_ = "gold-price")>{"Harga per gram"},
                        div_<(class_ = "input-with-prefix")>(
                            span<>{"Rp"},
                            input<(
                                id         = "gold-price",
                                class_     = "input",
                                type       = "number",
                                name_      = "price_per_gram",
                                value      = "1145000",
                                min        = "0",
                                step       = "1000",
                                aria_label = "Harga emas per gram"
                            )>
                        ),
                        small<(class_ = "hint")>{"Harga acuan ILE · diperbarui pukul 09.00"}
                    ),
                    div_<(class_ = "field")>(
                        label<(for_ = "tx-employee")>{"Petugas"},
                        select_<(id = "tx-employee", class_ = "select", name_ = "employee")>(
                            option<(value = "rani", selected)>{"Rani Amelia — Branch Staff"},
                            option<(value = "nadia")>{"Nadia Putri — Branch Staff"},
                            option<(value = "dimas")>{"Dimas Saputra — Branch Staff"}
                        ),
                        small<(class_ = "hint")>{"Branch Staff dan pimpinan sama-sama dapat mencatat transaksi."}
                    )
                ),
                div_<(class_ = "divider")>{},
                div_<(class_ = "grid two form-summary-grid")>(
                    div_<(class_ = "field")>(
                        label<(for_ = "tx-notes")>{"Catatan transaksi"},
                        textarea<(
                            id          = "tx-notes",
                            class_      = "input",
                            name_       = "notes",
                            rows        = "3",
                            placeholder = "Catatan kondisi atau informasi tambahan"
                        )>{""}
                    ),
                    div_<(class_ = "estimate-card")>(
                        div_<(class_ = "estimate-head")>(span<>{"Estimasi pembayaran"}, span<(class_ = "estimate-mark")>{"◈"}),
                        div_<(class_ = "kv")>(span<(class_ = "k")>{"Berat"}, span<(class_ = "v")>{"8,25 gram"}),
                        div_<(class_ = "kv")>(span<(class_ = "k")>{"Harga emas"}, span<(class_ = "v")>{"Rp 1.145.000 / gr"}),
                        div_<(class_ = "kv")>(span<(class_ = "k")>{"Biaya layanan"}, span<(class_ = "v")>{"− Rp 996.250"}),
                        div_<(class_ = "kv total-kv")>(
                            span<(class_ = "k")>{"Total estimasi"}, strong<(class_ = "v")>{"Rp 8.450.000"}
                        )
                    )
                ),
                div_<(class_ = "form-consent")>(
                    input<(type = "checkbox", name_ = "verified", checked)>,
                    span<>{"Saya telah memeriksa detail transaksi dan identitas pelanggan."}
                ),
                div_<(class_ = "form-actions")>(
                    a<(class_    = "btn ghost",
                       href      = "demo/transactions",
                       hx_get    = "demo/transactions",
                       hx_target = "#app-shell",
                       hx_swap   = "outerHTML")>{"Simpan sebagai draft"},
                    span<(id = "tx-save-loading", class_ = "loading-inline")>(span<(class_ = "spinner")>{}, "Menyimpan…"),
                    button<(class_ = "btn primary lg", type = "submit")>{"Lanjut ke pembayaran →"}
                )
            )
        )
    );

    return AppShell("transactions", "Transaksi Baru", "Pencatatan transaksi emas pelanggan", content, currentRole);
}
