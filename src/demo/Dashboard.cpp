#include <mup/html.h>

#include <string>

std::string AppShell(std::string currentPage, std::string pageTitle, std::string subtitle, std::string pageContent, std::string currentRole = "Branch Staff");
std::string StatCard(std::string label, std::string value, std::string detail, std::string icon, std::string tone);
std::string StatusBadge(std::string label, std::string tone);

// GET demo/dashboard
std::string Dashboard(std::string currentRole) {
    using namespace mup::html;

    auto content = div_<>(
        div_<(class_ = "page-title-row")>(
            div_<>(
                span<(class_ = "eyebrow")>{"SENIN, 27 NOVEMBER 2026"},
                h2<(class_ = "page-heading")>{"Selamat pagi, Rani 👋"},
                p<(class_ = "page-lead")>{"Berikut ringkasan operasional cabang Dago hari ini."}
            ),
            a<(class_ = "btn primary", href = "demo/transactions/new", hx_get = "demo/transactions/new", hx_target = "#app-shell", hx_swap = "outerHTML")>(
                span<>{"＋"},
                "Transaksi Baru"
            )
        ),
        div_<(class_ = "sync-hero")>(
            span<(class_ = "sync-symbol")>{"↻"},
            div_<>(
                strong<>{"Pola sinkronisasi real-time"},
                p<>{"Antarmuka siap menerima pembaruan lintas perangkat saat backend terhubung. Data ini adalah mock."}
            ),
            span<(class_ = "pill live")>(
                span<(class_ = "dot")>{},
                "Demo"
            )
        ),
        div_<(class_ = "grid stats-4 dashboard-stats")>(
            StatCard("Transaksi hari ini", currentRole == "Management" ? "186" : currentRole == "Branch Leader" ? "28" : "5", currentRole == "Management" ? "Seluruh jaringan ILE" : currentRole == "Branch Leader" ? "Cabang Bandung — Dago" : "Transaksi saya", "◆", ""),
            StatCard("Nilai transaksi", currentRole == "Management" ? "Rp 1,42 M" : currentRole == "Branch Leader" ? "Rp 184,6 jt" : "Rp 31,6 jt", "Nilai katalog demo hari ini", "◈", "gold"),
            StatCard("Menunggu proses", currentRole == "Management" ? "23" : currentRole == "Branch Leader" ? "04" : "01", currentRole == "Management" ? "Di semua cabang" : "Perlu ditindaklanjuti", "◷", ""),
            StatCard(currentRole == "Management" ? "Kehadiran jaringan" : "Kehadiran", currentRole == "Management" ? "94,8%" : currentRole == "Branch Leader" ? "92%" : "100%", currentRole == "Management" ? "Seluruh peran termasuk Management" : "Rekap kehadiran demo", "♙", "")
        ),
        div_<(class_ = "grid two dashboard-main-grid")>(
            section<(class_ = "card")>(
                header<(class_ = "card-head")>(
                    div_<>(
                        h3<>{"Aktivitas transaksi"},
                        p<(class_ = "muted")>{"Pergerakan transaksi cabang hari ini"}
                    ),
                    span<(class_ = "spacer")>{},
                    a<(href = "demo/transactions", hx_get = "demo/transactions", hx_target = "#app-shell", hx_swap = "outerHTML")>{"Lihat semua →"}
                ),
                div_<(class_ = "card-body")>(
                    div_<(class_ = "mini-chart-head")>(
                        strong<(class_ = "chart-total")>{"Rp 184.650.000"},
                        span<(class_ = "badge green")>{"↑ 12,4%"}
                    ),
                    div_<(class_ = "chart-bars", aria_label = "Grafik transaksi per jam")>(
                        div_<(class_ = "chart-col")>(span<(class_ = "chart-bar h32")>{}, small<>{"09"}),
                        div_<(class_ = "chart-col")>(span<(class_ = "chart-bar h46")>{}, small<>{"10"}),
                        div_<(class_ = "chart-col")>(span<(class_ = "chart-bar gold-bar h68")>{}, small<>{"11"}),
                        div_<(class_ = "chart-col")>(span<(class_ = "chart-bar h55")>{}, small<>{"12"}),
                        div_<(class_ = "chart-col")>(span<(class_ = "chart-bar h82")>{}, small<>{"13"}),
                        div_<(class_ = "chart-col")>(span<(class_ = "chart-bar h62")>{}, small<>{"14"}),
                        div_<(class_ = "chart-col")>(span<(class_ = "chart-bar gold-bar h92")>{}, small<>{"15"}),
                        div_<(class_ = "chart-col")>(span<(class_ = "chart-bar h48")>{}, small<>{"16"}),
                        div_<(class_ = "chart-col")>(span<(class_ = "chart-bar h72")>{}, small<>{"17"}),
                        div_<(class_ = "chart-col")>(span<(class_ = "chart-bar h40")>{}, small<>{"18"})
                    ),
                    div_<(class_ = "chart-legend")>(
                        span<>(
                            i<(class_ = "legend-blue")>{},
                            " Jumlah transaksi"
                        ),
                        span<>(
                            i<(class_ = "legend-gold")>{},
                            " Nilai penjualan emas"
                        )
                    )
                )
            ),
            section<(class_ = "card")>(
                header<(class_ = "card-head")>(
                    div_<>(
                        h3<>{"Kehadiran tim"},
                        p<(class_ = "muted")>{"Lokasi check-in tercatat hari ini"}
                    ),
                    span<(class_ = "spacer")>{},
                    a<(href = "demo/attendance", hx_get = "demo/attendance", hx_target = "#app-shell", hx_swap = "outerHTML")>{"Detail"}
                ),
                div_<(class_ = "card-body")>(
                    div_<(class_ = "attendance-map")>(
                        span<(class_ = "map-road road-one")>{},
                        span<(class_ = "map-road road-two")>{},
                        span<(class_ = "map-road road-three")>{},
                        span<(class_ = "map-park")>{"TAMAN CIKAPAYANG"},
                        span<(class_ = "map-pin pin-one", title_ = "Nadia Putri · 08:42")>(mup::RuntimeAttr{"data-id=\"EMP-024\""}, "●"),
                        span<(class_ = "map-pin pin-two", title_ = "Dimas Saputra · 08:51")>(mup::RuntimeAttr{"data-id=\"EMP-031\""}, "●"),
                        span<(class_ = "map-pin pin-three", title_ = "Rani Amelia · 08:57")>(mup::RuntimeAttr{"data-id=\"EMP-018\""}, "●"),
                        div_<(class_ = "map-caption")>(
                            span<(class_ = "map-caption-icon")>{"⌖"},
                            span<>(
                                strong<>{"Cabang Dago"},
                                small<>{"Lokasi demo · 11 check-in"}
                            )
                        )
                    ),
                    div_<(class_ = "map-legend")>(
                        span<>(i<(class_ = "legend-dot green-dot")>{}, " Tepat waktu"),
                        span<>(i<(class_ = "legend-dot amber-dot")>{}, " Terlambat")
                    )
                )
            )
        ),
        div_<(class_ = "grid two")>(
            section<(class_ = "card")>(
                header<(class_ = "card-head")>(
                    h3<>{"Transaksi terbaru"},
                    span<(class_ = "spacer")>{},
                    a<(href = "demo/transactions", hx_get = "demo/transactions", hx_target = "#app-shell", hx_swap = "outerHTML")>{"Semua transaksi →"}
                ),
                div_<(class_ = "table-wrap dashboard-table")>(
                    table<(class_ = "tbl")>(
                        thead<>(
                            tr<>(th<>{"ID / Pelanggan"}, th<>{"Jenis"}, th<>{"Nilai"}, th<>{"Status"})
                        ),
                        tbody<>(
                            tr<(class_ = "click", hx_get = "demo/transactions/TRX-2026-0842", hx_target = "#modal-container", hx_swap = "innerHTML")>(
                                td<>(strong<>{"TRX-2026-0842"}, small<(class_ = "table-sub")>{"Siti Nurhaliza"}),
                                td<>{"Jual emas"},
                                td<(class_ = "num")>{"Rp 8.450.000"},
                                td<>(StatusBadge("Menunggu", "amber"))
                            ),
                            tr<(class_ = "click", hx_get = "demo/transactions/TRX-2026-0841", hx_target = "#modal-container", hx_swap = "innerHTML")>(
                                td<>(strong<>{"TRX-2026-0841"}, small<(class_ = "table-sub")>{"Fajar Maulana"}),
                                td<>{"Buyback"},
                                td<(class_ = "num")>{"Rp 12.200.000"},
                                td<>(StatusBadge("Selesai", "green"))
                            ),
                            tr<(class_ = "click", hx_get = "demo/transactions/TRX-2026-0840", hx_target = "#modal-container", hx_swap = "innerHTML")>(
                                td<>(strong<>{"TRX-2026-0840"}, small<(class_ = "table-sub")>{"Maya Puspita"}),
                                td<>{"Emas batangan"},
                                td<(class_ = "num")>{"Rp 5.775.000"},
                                td<>(StatusBadge("Diproses", "blue"))
                            )
                        )
                    )
                )
            ),
            section<(class_ = "card")>(
                header<(class_ = "card-head")>(
                    h3<>{"Ringkasan tim"},
                    span<(class_ = "spacer")>{},
                    a<(href = "demo/performance", hx_get = "demo/performance", hx_target = "#app-shell", hx_swap = "outerHTML")>{"Lihat kinerja →"}
                ),
                div_<(class_ = "card-body team-summary")>(
                    div_<(class_ = "team-row")>(mup::RuntimeAttr{"data-id=\"EMP-024\""},
                        span<(class_ = "avatar avatar-small")>{"NP"},
                        div_<>(
                            strong<>{"Nadia Putri"},
                            small<>{"Branch Staff · 8 transaksi"}
                        ),
                        span<(class_ = "team-value")>{"Rp 42,8 jt"}
                    ),
                    div_<(class_ = "team-row")>(mup::RuntimeAttr{"data-id=\"EMP-031\""},
                        span<(class_ = "avatar avatar-small avatar-blue")>{"DS"},
                        div_<>(
                            strong<>{"Dimas Saputra"},
                            small<>{"Branch Staff · 6 transaksi"}
                        ),
                        span<(class_ = "team-value")>{"Rp 38,2 jt"}
                    ),
                    div_<(class_ = "team-row")>(mup::RuntimeAttr{"data-id=\"EMP-018\""},
                        span<(class_ = "avatar avatar-small avatar-violet")>{"RA"},
                        div_<>(
                            strong<>{"Rani Amelia"},
                            small<>{"Branch Staff · 5 transaksi"}
                        ),
                        span<(class_ = "team-value")>{"Rp 31,6 jt"}
                    ),
                    div_<(class_ = "alert-inline")>(
                        span<>{"✦"},
                        p<>{StatusBadge("Pengingat", "amber"), " 1 transaksi perlu verifikasi sebelum tutup buku."}
                    )
                )
            )
        ),
        div_<(class_ = "activity-footer")>(
            span<(class_ = "live-pulse")>{},
            "Contoh pembaruan lintas perangkat · belum terhubung ke server",
            a<(href = "demo/notifications", hx_get = "demo/notifications", hx_target = "#app-shell", hx_swap = "outerHTML")>{"Pusat notifikasi"}
        )
    );

    return AppShell(
        "dashboard",
        "Ringkasan",
        "Pantau aktivitas dan performa cabang dalam satu tempat",
        content,
        currentRole
    );
}
