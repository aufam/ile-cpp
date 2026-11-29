#include <mup/html.h>

#include <string>

std::string StatusBadge(std::string label, std::string tone);

// GET demo/transactions/detail
std::string TransactionDetail() {
    using namespace mup::html;

    return div_<(class_ = "modal-overlay")>(
        section<(class_ = "modal wide", role = "dialog", aria_labelledby = "transaction-detail-title")>(
            header<(class_ = "modal-head")>(
                div_<>(
                    span<(class_ = "eyebrow")>{"DETAIL TRANSAKSI"},
                    h3<(id = "transaction-detail-title")>{"TRX-2026-0842"}
                ),
                button<(class_ = "icon-button", type = "button", aria_label = "Tutup detail")>(
                    hx_get = "demo/modal/closed",
                    hx_target = "#modal-container",
                    hx_swap = "innerHTML",
                    "×"
                )
            ),
            div_<(class_ = "modal-body")>(
                div_<(class_ = "detail-summary")>(
                    div_<>(span<(class_ = "k")>{"Status"}, StatusBadge("Menunggu verifikasi", "amber")),
                    div_<>(span<(class_ = "k")>{"Dibuat"}, strong<>{"27 Nov 2026 · 09:32 WIB"}),
                    div_<>(span<(class_ = "k")>{"Cabang"}, strong<>{"Bandung — Dago"})
                ),
                div_<(class_ = "grid two")>(
                    section<(class_ = "detail-card")>(
                        h4<>{"Pelanggan"},
                        div_<(class_ = "detail-person")>(span<(class_ = "avatar")>{"SN"}, div_<>(strong<>{"Siti Nurhaliza"}, small<>{"0812 3456 4821"})),
                        div_<(class_ = "kv")>(span<(class_ = "k")>{"Nomor identitas"}, span<(class_ = "v")>{"•••• •••• 4832"}),
                        div_<(class_ = "kv")>(span<(class_ = "k")>{"Petugas"}, span<(class_ = "v")>{"Nadia Putri"})
                    ),
                    section<(class_ = "detail-card")>(
                        h4<>{"Rincian emas"},
                        div_<(class_ = "kv")>(span<(class_ = "k")>{"Jenis"}, span<(class_ = "v")>{"Jual emas perhiasan"}),
                        div_<(class_ = "kv")>(span<(class_ = "k")>{"Kadar"}, span<(class_ = "v")>{"18 karat"}),
                        div_<(class_ = "kv")>(span<(class_ = "k")>{"Berat bersih"}, span<(class_ = "v")>{"8,25 gram"}),
                        div_<(class_ = "kv")>(span<(class_ = "k")>{"Harga acuan"}, span<(class_ = "v")>{"Rp 1.145.000 / gram"}),
                        div_<(class_ = "kv total-kv")>(span<(class_ = "k")>{"Total"}, strong<(class_ = "v")>{"Rp 8.450.000"})
                    )
                ),
                section<(class_ = "history-panel")>(
                    h4<>{"Riwayat transaksi"},
                    div_<(class_ = "history-item")>(span<>{"09:32 · Transaksi dicatat oleh Nadia Putri"}, StatusBadge("Dibuat", "blue")),
                    div_<(class_ = "history-item")>(span<>{"09:35 · Menunggu pemeriksaan pimpinan cabang"}, StatusBadge("Menunggu", "amber"))
                )
            ),
            footer<(class_ = "modal-foot")>(
                button<(class_ = "btn ghost", type = "button", hx_get = "demo/transactions/TRX-2026-0842/edit", hx_target = "#app-shell", hx_swap = "outerHTML")>{"Ubah transaksi"},
                button<(class_ = "btn danger", type = "button", hx_delete = "demo/transactions/TRX-2026-0842", hx_target = "#modal-container", hx_swap = "innerHTML", hx_confirm = "Batalkan transaksi TRX-2026-0842?")>{"Batalkan"},
                button<(class_ = "btn primary", type = "button", hx_post = "demo/transactions/TRX-2026-0842/verify", hx_target = "#modal-container", hx_swap = "innerHTML")>{"Verifikasi transaksi"}
            )
        )
    );
}
