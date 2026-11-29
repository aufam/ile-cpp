#include <mup/html.h>

#include <string>

std::string StatusBadge(std::string label, std::string tone);

// GET demo/notifications/panel
std::string NotificationPanel() {
    using namespace mup::html;

    return aside<>(
        (id = "notification-panel", class_ = "notification-panel", hidden, aria_label = "Notifikasi"),
        div_<(class_ = "notification-panel-head")>(
            div_<>(
                h3<>{"Notifikasi"},
                span<(class_ = "badge blue")>{"3 baru"}
            ),
            button<(class_ = "icon-button", type = "button", aria_label = "Tutup notifikasi")>(
                hx_get = "demo/notifications/closed",
                hx_target = "#notification-panel",
                hx_swap = "outerHTML",
                "×"
            )
        ),
        div_<(class_ = "notification-item unread")>(
            span<(class_ = "notice-icon blue")>{"◆"},
            div_<>(
                strong<>{"Transaksi menunggu verifikasi"},
                p<>{"TRX-2026-0842 · Rp 8.450.000"},
                small<>{"2 menit lalu · Dago"}
            ),
            StatusBadge("Baru", "blue")
        ),
        div_<(class_ = "notification-item unread")>(
            span<(class_ = "notice-icon green")>{"◷"},
            div_<>(
                strong<>{"Check-in berhasil"},
                p<>{"Nadia Putri hadir di cabang Dago."},
                small<>{"18 menit lalu"}
            ),
            StatusBadge("Absensi", "green")
        ),
        div_<(class_ = "notification-item")>(
            span<(class_ = "notice-icon amber")>{"≋"},
            div_<>(
                strong<>{"Antrian baru"},
                p<>{"Pelanggan Asep Hidayat · Jual emas"},
                small<>{"31 menit lalu"}
            ),
            StatusBadge("Antrian", "amber")
        ),
        a<(class_ = "notification-all", href = "demo/notifications", hx_get = "demo/notifications", hx_target = "#app-shell", hx_swap = "outerHTML")>{"Lihat semua notifikasi →"}
    );
}
