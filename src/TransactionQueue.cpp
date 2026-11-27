#include <mup/html.h>

#include <string>

std::string AppShell(std::string currentPage, std::string pageTitle, std::string subtitle, std::string pageContent, std::string currentRole = "Branch Staff");
std::string StatusBadge(std::string label, std::string tone);

// GET demo/queue
std::string TransactionQueue(std::string currentRole) {
    using namespace mup::html;

    auto content = div_<>(
        div_<(class_ = "page-title-row")>(
            div_<>(
                span<(class_ = "eyebrow")>{"OPERASIONAL · REAL-TIME"},
                h2<(class_ = "page-heading")>{"Antrian transaksi"},
                p<(class_ = "page-lead")>{"Atur alur layanan pelanggan dan pantau transaksi yang sedang diproses."}
            ),
            div_<(class_ = "queue-live-pill")>(span<(class_ = "live-pulse")>{}, "Simulasi · 3 perangkat")
        ),
        div_<(class_ = "grid stats-4")>(
            div_<(class_ = "stat-card")>(span<(class_ = "k")>{"Menunggu"}, strong<(class_ = "v")>{"03"}, small<>{"Waktu tunggu rata-rata 6 mnt"}),
            div_<(class_ = "stat-card gold")>(span<(class_ = "k")>{"Sedang dilayani"}, strong<(class_ = "v")>{"02"}, small<>{"2 petugas aktif"}),
            div_<(class_ = "stat-card")>(span<(class_ = "k")>{"Selesai hari ini"}, strong<(class_ = "v")>{"24"}, small<>{"Rata-rata layanan 18 mnt"}),
            div_<(class_ = "stat-card")>(span<(class_ = "k")>{"Pelanggan menunggu"}, strong<(class_ = "v")>{"05"}, small<>{"Estimasi terlama 14 mnt"})
        ),
        div_<(class_ = "sync-hero queue-sync")>(
            span<(class_ = "sync-symbol")>{"↻"},
            div_<>(strong<>{"Pola sinkronisasi antrian"}, p<>{"Pembaruan dari meja layanan lain akan tampil setelah WebSocket backend dihubungkan."}),
            span<(class_ = "pill live")>(span<(class_ = "dot")>{}, "Demo")
        ),
        div_<(class_ = "grid queue-board")>(
            section<(class_ = "queue-column waiting-column")>(
                header<(class_ = "queue-column-head")>(
                    span<(class_ = "queue-column-icon waiting-icon")>{"◷"},
                    div_<>(h3<>{"Menunggu"}, small<>{"Pelanggan berikutnya"}),
                    span<(class_ = "queue-count")>{"3"}
                ),
                div_<(id = "queue-waiting", class_ = "queue-list")>(
                    article<(class_ = "queue-ticket")>(
                        div_<(class_ = "ticket-number")>{"A-028"},
                        div_<(class_ = "ticket-details")>(strong<>{"Asep Hidayat"}, small<>{"Buyback · 12 gram · 4 menit"}),
                        div_<(class_ = "ticket-foot")>(span<>{"Menunggu"}, span<>{"Dibuat 09:37"}),
                        button<(class_ = "btn primary sm", type = "button", hx_post = "demo/queue/A-028/start", hx_target = "#queue-waiting", hx_swap = "outerHTML")>{"Panggil"}
                    ),
                    article<(class_ = "queue-ticket")>(
                        div_<(class_ = "ticket-number ticket-blue")>{"A-029"},
                        div_<(class_ = "ticket-details")>(strong<>{"Dewi Kartika"}, small<>{"Emas batangan · 5 gram · 2 menit"}),
                        div_<(class_ = "ticket-foot")>(span<>{"Menunggu"}, span<>{"Dibuat 09:39"}),
                        button<(class_ = "btn secondary sm", type = "button", hx_post = "demo/queue/A-029/start", hx_target = "#queue-waiting", hx_swap = "outerHTML")>{"Panggil"}
                    ),
                    article<(class_ = "queue-ticket")>(
                        div_<(class_ = "ticket-number ticket-violet")>{"A-030"},
                        div_<(class_ = "ticket-details")>(strong<>{"Hendra Wijaya"}, small<>{"Penjualan · konsultasi"}),
                        div_<(class_ = "ticket-foot")>(span<>{"Menunggu"}, span<>{"Dibuat 09:41"}),
                        button<(class_ = "btn secondary sm", type = "button", hx_post = "demo/queue/A-030/start", hx_target = "#queue-waiting", hx_swap = "outerHTML")>{"Panggil"}
                    )
                )
            ),
            section<(class_ = "queue-column processing-column")>(
                header<(class_ = "queue-column-head")>(
                    span<(class_ = "queue-column-icon processing-icon")>{"◌"},
                    div_<>(h3<>{"Sedang diproses"}, small<>{"Layanan berlangsung"}),
                    span<(class_ = "queue-count processing-count")>{"2"}
                ),
                div_<(id = "queue-processing", class_ = "queue-list")>(
                    article<(class_ = "queue-ticket processing-ticket")>(
                        div_<(class_ = "ticket-number ticket-gold")>{"A-026"},
                        div_<(class_ = "ticket-details")>(strong<>{"Lina Marlina"}, small<>{"Taksir perhiasan · 9,5 gram"}),
                        div_<(class_ = "ticket-assignee")>(span<(class_ = "avatar avatar-small")>{"NP"}, " Nadia Putri · 12 mnt"),
                        div_<(class_ = "ticket-foot")>(StatusBadge("Verifikasi kadar", "blue"), span<>{"Estimasi 6 mnt"}),
                        button<(class_ = "btn secondary sm", type = "button", hx_post = "demo/queue/A-026/complete", hx_target = "#queue-processing", hx_swap = "outerHTML")>{"Tandai selesai"}
                    ),
                    article<(class_ = "queue-ticket processing-ticket")>(
                        div_<(class_ = "ticket-number ticket-violet")>{"A-027"},
                        div_<(class_ = "ticket-details")>(strong<>{"Bambang Santoso"}, small<>{"Buyback · emas 22K"}),
                        div_<(class_ = "ticket-assignee")>(span<(class_ = "avatar avatar-small avatar-blue")>{"DS"}, " Dimas Saputra · 7 mnt"),
                        div_<(class_ = "ticket-foot")>(StatusBadge("Input pembayaran", "amber"), span<>{"Estimasi 3 mnt"}),
                        button<(class_ = "btn secondary sm", type = "button", hx_post = "demo/queue/A-027/complete", hx_target = "#queue-processing", hx_swap = "outerHTML")>{"Tandai selesai"}
                    )
                )
            ),
            section<(class_ = "queue-column completed-column")>(
                header<(class_ = "queue-column-head")>(
                    span<(class_ = "queue-column-icon completed-icon")>{"✓"},
                    div_<>(h3<>{"Selesai"}, small<>{"Layanan tuntas hari ini"}),
                    span<(class_ = "queue-count completed-count")>{"24"}
                ),
                div_<(id = "queue-completed", class_ = "queue-list")>(
                    article<(class_ = "queue-ticket completed-ticket")>(
                        div_<(class_ = "ticket-number completed-number")>{"A-025"},
                        div_<(class_ = "ticket-details")>(strong<>{"Tuti Handayani"}, small<>{"Emas batangan · 2 gram"}),
                        div_<(class_ = "ticket-assignee")>(span<(class_ = "avatar avatar-small avatar-green")>{"RA"}, " Rani Amelia"),
                        div_<(class_ = "ticket-foot")>(StatusBadge("Selesai", "green"), span<>{"09:26"})
                    ),
                    article<(class_ = "queue-ticket completed-ticket")>(
                        div_<(class_ = "ticket-number completed-number")>{"A-024"},
                        div_<(class_ = "ticket-details")>(strong<>{"Rudi Hartono"}, small<>{"Jual emas · 5,2 gram"}),
                        div_<(class_ = "ticket-assignee")>(span<(class_ = "avatar avatar-small")>{"NP"}, " Nadia Putri"),
                        div_<(class_ = "ticket-foot")>(StatusBadge("Selesai", "green"), span<>{"09:08"})
                    ),
                    a<(class_ = "queue-history-link", href = "demo/transactions", hx_get = "demo/transactions", hx_target = "#app-shell", hx_swap = "outerHTML")>{"Lihat riwayat transaksi →"}
                )
            )
        ),
        form<>(
            (
                class_ = "queue-announce-form role-branch-only",
                mup::RuntimeAttr{"hx-ws:send"},
                hx_target = "#queue-activity",
                hx_swap = "afterbegin"
            ),
            input<(type = "hidden", name_ = "event", value = "queue:subscribe")>,
            button<(class_ = "btn ghost sm", type = "submit")>{"Hubungkan kanal antrian"},
            p<(class_ = "wf-note")>{"Pembaruan antrian real-time menggunakan kanal WebSocket demo; server tidak terhubung pada pratinjau ini."}
        ),
        section<(id = "queue-activity", class_ = "card queue-activity")>(
            header<(class_ = "card-head")>(h3<>{"Aktivitas antrian"}, span<(class_ = "spacer")>{}, span<(class_ = "pill live")>(span<(class_ = "dot")>{}, "Pola update")),
            div_<(class_ = "history-item")>(span<>{"09:41 · A-030 masuk ke antrian"}, StatusBadge("Pelanggan baru", "blue")),
            div_<(class_ = "history-item")>(span<>{"09:37 · A-028 menunggu petugas"}, StatusBadge("Menunggu", "amber")),
            div_<(class_ = "history-item")>(span<>{"09:26 · A-025 selesai dilayani oleh Rani Amelia"}, StatusBadge("Selesai", "green"))
        )
    );

    return AppShell("queue", "Antrian Transaksi", "Alur layanan pelanggan cabang secara real-time", content, currentRole);
}
