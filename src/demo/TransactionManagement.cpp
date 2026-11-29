#include <mup/html.h>

#include <string>

std::string AppShell(
    std::string currentPage,
    std::string pageTitle,
    std::string subtitle,
    std::string pageContent,
    std::string currentRole = "Branch Staff"
);
std::string StatusBadge(std::string label, std::string tone);

// GET demo/transactions
std::string TransactionManagement(std::string currentRole) {
    using namespace mup::html;

    auto content = div_<>(
        div_<(class_ = "page-title-row")>(
            div_<>(
                span<(class_ = "eyebrow")>{"OPERASIONAL CABANG"},
                h2<(class_ = "page-heading")>{"Transaksi emas"},
                p<(class_ = "page-lead")>{"Kelola penjualan, buyback, dan riwayat transaksi cabang."}
            ),
            a<(class_    = "btn primary",
               href      = "demo/transactions/new",
               hx_get    = "demo/transactions/new",
               hx_target = "#app-shell",
               hx_swap   = "outerHTML")>("＋ Transaksi Baru")
        ),
        div_<(class_ = "grid stats-4 compact-stats")>(
            div_<(class_ = "stat-card")>(
                span<(class_ = "k")>{"Hari ini"}, strong<(class_ = "v")>{"28"}, small<>{"↑ 12% dari kemarin"}
            ),
            div_<(class_ = "stat-card gold")>(
                span<(class_ = "k")>{"Nilai transaksi"}, strong<(class_ = "v")>{"Rp 184,6 jt"}, small<>{"Total nilai hari ini"}
            ),
            div_<(class_ = "stat-card")>(
                span<(class_ = "k")>{"Menunggu"}, strong<(class_ = "v")>{"04"}, small<>{"Perlu ditindaklanjuti"}
            ),
            div_<(class_ = "stat-card")>(
                span<(class_ = "k")>{"Selesai"}, strong<(class_ = "v")>{"24"}, small<>{"86% transaksi selesai"}
            )
        ),
        section<(class_ = "card transaction-panel")>(
            form<>(
                (class_       = "filter-bar transaction-filters",
                 hx_get       = "demo/transactions",
                 hx_target    = "#transaction-results",
                 hx_trigger   = "input changed delay:350ms, change",
                 hx_indicator = "#transaction-loading"),
                div_<(class_ = "field search-field")>(
                    label<(for_ = "tx-search")>{"Cari transaksi"},
                    input<(
                        id           = "tx-search",
                        class_       = "input",
                        type         = "search",
                        name_        = "q",
                        placeholder  = "ID transaksi atau nama pelanggan…",
                        autocomplete = "off"
                    )>
                ),
                div_<(class_ = "field")>(
                    label<(for_ = "tx-status")>{"Status"},
                    select_<(id = "tx-status", class_ = "select", name_ = "status")>(
                        option<(value = "all")>{"Semua status"},
                        option<(value = "pending")>{"Menunggu"},
                        option<(value = "processing")>{"Diproses"},
                        option<(value = "complete")>{"Selesai"},
                        option<(value = "cancelled")>{"Dibatalkan"}
                    )
                ),
                div_<(class_ = "field")>(
                    label<(for_ = "tx-type")>{"Jenis transaksi"},
                    select_<(id = "tx-type", class_ = "select", name_ = "type")>(
                        option<(value = "all")>{"Semua jenis"},
                        option<(value = "sale")>{"Penjualan"},
                        option<(value = "buyback")>{"Buyback"},
                        option<(value = "bar")>{"Emas batangan"}
                    )
                ),
                div_<(class_ = "field")>(
                    label<(for_ = "tx-date")>{"Tanggal"},
                    input<(id = "tx-date", class_ = "input", type = "date", name_ = "date", value = "2026-11-27")>
                ),
                button<(class_ = "btn secondary", type = "submit")>{"Terapkan"}
            ),
            div_<(id = "transaction-loading", class_ = "loading-inline")>(span<(class_ = "spinner")>{}, "Memuat transaksi…"),
            div_<(id = "transaction-results")>(
                div_<(class_ = "table-wrap")>(table<(class_ = "tbl transaction-table")>(
                    thead<>(tr<>(
                        th<>{"Transaksi"},
                        th<>{"Pelanggan"},
                        th<>{"Jenis / Berat"},
                        th<>{"Petugas"},
                        th<>{"Waktu"},
                        th<(class_ = "num")>{"Total"},
                        th<>{"Status"}
                    )),
                    tbody<>(
                        tr<(class_    = "click",
                            hx_get    = "demo/transactions/TRX-2026-0842",
                            hx_target = "#modal-container",
                            hx_swap   = "innerHTML")>(
                            td<>(strong<>{"TRX-2026-0842"}, small<(class_ = "table-sub")>{"#0842"}),
                            td<>(strong<>{"Siti Nurhaliza"}, small<(class_ = "table-sub")>{"0812 •••• 4821"}),
                            td<>(strong<>{"Jual emas 18K"}, small<(class_ = "table-sub")>{"8,25 gram"}),
                            td<>{"Nadia Putri"},
                            td<>(strong<>{"09:32"}, small<(class_ = "table-sub")>{"27 Nov 2026"}),
                            td<(class_ = "num")>{"Rp 8.450.000"},
                            td<>(StatusBadge("Menunggu", "amber"))
                        ),
                        tr<(class_    = "click",
                            hx_get    = "demo/transactions/TRX-2026-0841",
                            hx_target = "#modal-container",
                            hx_swap   = "innerHTML")>(
                            td<>(strong<>{"TRX-2026-0841"}, small<(class_ = "table-sub")>{"#0841"}),
                            td<>(strong<>{"Fajar Maulana"}, small<(class_ = "table-sub")>{"0813 •••• 1009"}),
                            td<>(strong<>{"Buyback 22K"}, small<(class_ = "table-sub")>{"12,10 gram"}),
                            td<>{"Dimas Saputra"},
                            td<>(strong<>{"09:14"}, small<(class_ = "table-sub")>{"27 Nov 2026"}),
                            td<(class_ = "num")>{"Rp 12.200.000"},
                            td<>(StatusBadge("Selesai", "green"))
                        ),
                        tr<(class_    = "click",
                            hx_get    = "demo/transactions/TRX-2026-0840",
                            hx_target = "#modal-container",
                            hx_swap   = "innerHTML")>(
                            td<>(strong<>{"TRX-2026-0840"}, small<(class_ = "table-sub")>{"#0840"}),
                            td<>(strong<>{"Maya Puspita"}, small<(class_ = "table-sub")>{"0821 •••• 7753"}),
                            td<>(strong<>{"Emas batangan 5g"}, small<(class_ = "table-sub")>{"5 gram · 24K"}),
                            td<>{"Rani Amelia"},
                            td<>(strong<>{"08:56"}, small<(class_ = "table-sub")>{"27 Nov 2026"}),
                            td<(class_ = "num")>{"Rp 5.775.000"},
                            td<>(StatusBadge("Diproses", "blue"))
                        ),
                        tr<(class_    = "click",
                            hx_get    = "demo/transactions/TRX-2026-0839",
                            hx_target = "#modal-container",
                            hx_swap   = "innerHTML")>(
                            td<>(strong<>{"TRX-2026-0839"}, small<(class_ = "table-sub")>{"#0839"}),
                            td<>(strong<>{"Agus Setiawan"}, small<(class_ = "table-sub")>{"0857 •••• 9942"}),
                            td<>(strong<>{"Penjualan 24K"}, small<(class_ = "table-sub")>{"3,00 gram"}),
                            td<>{"Nadia Putri"},
                            td<>(strong<>{"08:21"}, small<(class_ = "table-sub")>{"27 Nov 2026"}),
                            td<(class_ = "num")>{"Rp 4.290.000"},
                            td<>(StatusBadge("Selesai", "green"))
                        ),
                        tr<(class_    = "click",
                            hx_get    = "demo/transactions/TRX-2026-0838",
                            hx_target = "#modal-container",
                            hx_swap   = "innerHTML")>(
                            td<>(strong<>{"TRX-2026-0838"}, small<(class_ = "table-sub")>{"#0838"}),
                            td<>(strong<>{"Nur Aisyah"}, small<(class_ = "table-sub")>{"0812 •••• 6310"}),
                            td<>(strong<>{"Buyback 18K"}, small<(class_ = "table-sub")>{"6,70 gram"}),
                            td<>{"Dimas Saputra"},
                            td<>(strong<>{"17:42"}, small<(class_ = "table-sub")>{"26 Nov 2026"}),
                            td<(class_ = "num")>{"Rp 6.115.000"},
                            td<>(StatusBadge("Perlu revisi", "red"))
                        )
                    )
                )),
                div_<(class_ = "table-summary")>(
                    span<>{"Menampilkan 1–5 dari 128 transaksi"},
                    span<(class_ = "spacer")>{},
                    div_<(class_ = "pagination")>(
                        button<(class_ = "btn ghost sm", type = "button", disabled)>{"‹"},
                        button<(
                            class_    = "page-number active",
                            type      = "button",
                            hx_get    = "demo/transactions?page=1",
                            hx_target = "#transaction-results",
                            hx_swap   = "innerHTML"
                        )>{"1"},
                        button<(
                            class_    = "page-number",
                            type      = "button",
                            hx_get    = "demo/transactions?page=2",
                            hx_target = "#transaction-results",
                            hx_swap   = "innerHTML"
                        )>{"2"},
                        button<(
                            class_    = "page-number",
                            type      = "button",
                            hx_get    = "demo/transactions?page=3",
                            hx_target = "#transaction-results",
                            hx_swap   = "innerHTML"
                        )>{"3"},
                        span<>{"…"},
                        button<(
                            class_    = "btn ghost sm",
                            type      = "button",
                            hx_get    = "demo/transactions?page=2",
                            hx_target = "#transaction-results",
                            hx_swap   = "innerHTML"
                        )>{"›"}
                    )
                )
            )
        ),
        div_<(class_ = "transaction-footnote")>(
            span<(class_ = "live-pulse")>{},
            "Pola pembaruan antrian lintas perangkat; data transaksi demo ini tidak tersinkron atau disimpan."
        ),
        section<(class_ = "card empty-demo")>(div_<(class_ = "empty")>(
            div_<(class_ = "icon")>{"⌕"},
            h4<>{"Tidak ada transaksi yang cocok"},
            p<>{"Coba ubah kata kunci atau filter pencarian."},
            button<>(
                (class_    = "btn secondary sm",
                 hx_get    = "demo/transactions",
                 hx_target = "#transaction-results",
                 hx_swap   = "innerHTML"),
                "Reset filter"
            )
        ))
    );

    return AppShell("transactions", "Transaksi", "Semua transaksi emas di cabang Bandung — Dago", content, currentRole);
}
