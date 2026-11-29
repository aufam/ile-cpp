#include <mup/html.h>

#include <string>

std::string AppShell(std::string currentPage, std::string pageTitle, std::string subtitle, std::string pageContent, std::string currentRole = "Branch Staff");
std::string StatusBadge(std::string label, std::string tone);

// GET demo/notifications
std::string NotificationCenter(std::string currentRole) {
    using namespace mup::html;

    auto content = div_<(id = "notification-center")>(
        div_<(class_ = "page-title-row")>(
            div_<>(
                span<(class_ = "eyebrow")>{"PUSAT INFORMASI CABANG"},
                h2<(class_ = "page-heading")>{"Notifikasi"},
                p<(class_ = "page-lead")>{"Pembaruan transaksi, absensi, dan aktivitas tim."}
            ),
            button<(class_ = "btn secondary", type = "button", hx_post = "demo/notifications/read-all", hx_target = "#notification-list", hx_swap = "innerHTML")>{"Tandai semua dibaca"}
        ),
        div_<(class_ = "notification-summary")>(
            span<(class_ = "notification-summary-icon")>{"♧"},
            div_<>(strong<>{"3 notifikasi belum dibaca"}, small<>{"Pratinjau notifikasi real-time · Data simulasi"}),
            span<(class_ = "spacer")>{},
            span<(class_ = "pill live")>(span<(class_ = "dot")>{}, "Demo")
        ),
        div_<(class_ = "notification-tabs")>(
            a<(class_ = "notification-tab active", href = "demo/notifications", hx_get = "demo/notifications?filter=all", hx_target = "#notification-center", hx_swap = "outerHTML", aria_current = "page")>{"Semua", span<(class_ = "tab-count")>{"8"}},
            a<(class_ = "notification-tab", href = "demo/notifications?filter=unread", hx_get = "demo/notifications?filter=unread", hx_target = "#notification-center", hx_swap = "outerHTML")>{"Belum dibaca", span<(class_ = "tab-count unread-count")>{"3"}},
            a<(class_ = "notification-tab", href = "demo/notifications?filter=transactions", hx_get = "demo/notifications?filter=transactions", hx_target = "#notification-center", hx_swap = "outerHTML")>{"Transaksi"},
            a<(class_ = "notification-tab", href = "demo/notifications?filter=attendance", hx_get = "demo/notifications?filter=attendance", hx_target = "#notification-center", hx_swap = "outerHTML")>{"Absensi"}
        ),
        section<(id = "notification-list", class_ = "notification-list-full")>(
            article<(class_ = "notification-row unread")>(
                span<(class_ = "notice-icon blue")>{"◆"},
                div_<(class_ = "notification-row-content")>(
                    div_<(class_ = "notification-row-heading")>(strong<>{"Transaksi menunggu verifikasi"}, StatusBadge("Baru", "blue")),
                    p<>{"TRX-2026-0842 dari Siti Nurhaliza senilai Rp 8.450.000 menunggu pemeriksaan pimpinan cabang."},
                    small<>{"2 menit lalu · Transaksi · Bandung — Dago"}
                ),
                button<(class_ = "notification-action", type = "button", aria_label = "Tandai sudah dibaca", hx_post = "demo/notifications/N-102/read", hx_target = "closest article", hx_swap = "outerHTML")>{"✓"}
            ),
            article<(class_ = "notification-row unread")>(
                span<(class_ = "notice-icon green")>{"◷"},
                div_<(class_ = "notification-row-content")>(
                    div_<(class_ = "notification-row-heading")>(strong<>{"Check-in berhasil"}, StatusBadge("Baru", "green")),
                    p<>{"Nadia Putri melakukan check-in pukul 08:42 dari area cabang Dago."},
                    small<>{"18 menit lalu · Absensi · Bandung — Dago"}
                ),
                button<(class_ = "notification-action", type = "button", aria_label = "Tandai sudah dibaca", hx_post = "demo/notifications/N-101/read", hx_target = "closest article", hx_swap = "outerHTML")>{"✓"}
            ),
            article<(class_ = "notification-row unread")>(
                span<(class_ = "notice-icon amber")>{"≋"},
                div_<(class_ = "notification-row-content")>(
                    div_<(class_ = "notification-row-heading")>(strong<>{"Pelanggan baru masuk antrian"}, StatusBadge("Baru", "amber")),
                    p<>{"Asep Hidayat menunggu layanan buyback. Nomor antrian A-028."},
                    small<>{"31 menit lalu · Antrian · Bandung — Dago"}
                ),
                button<(class_ = "notification-action", type = "button", aria_label = "Tandai sudah dibaca", hx_post = "demo/notifications/N-100/read", hx_target = "closest article", hx_swap = "outerHTML")>{"✓"}
            ),
            article<(class_ = "notification-row")>(
                span<(class_ = "notice-icon red")>{"!"},
                div_<(class_ = "notification-row-content")>(
                    div_<(class_ = "notification-row-heading")>(strong<>{"Kehadiran perlu ditinjau"}, StatusBadge("Perhatian", "amber")),
                    p<>{"Tiga karyawan Cabang Cimahi belum melakukan check-in hingga pukul 09:30."},
                    small<>{"1 jam lalu · Absensi · Cimahi"}
                ),
                a<(class_ = "notification-action", href = "demo/branches/BDG-CIMAHI", hx_get = "demo/branches/BDG-CIMAHI", hx_target = "#app-shell", hx_swap = "outerHTML", aria_label = "Lihat detail cabang")>{"→"}
            ),
            article<(class_ = "notification-row")>(
                span<(class_ = "notice-icon violet")>{"♙"},
                div_<(class_ = "notification-row-content")>(
                    div_<(class_ = "notification-row-heading")>(strong<>{"Karyawan baru bergabung"}, StatusBadge("Tim", "blue")),
                    p<>{"Fikri Ramadhan telah ditambahkan sebagai Branch Staff Bandung — Dago."},
                    small<>{"Kemarin, 16:20 · Karyawan"}
                ),
                a<(class_ = "notification-action", href = "demo/employees/EMP-038", hx_get = "demo/employees/EMP-038", hx_target = "#modal-container", hx_swap = "innerHTML", aria_label = "Lihat profil karyawan")>{"→"}
            ),
            article<(class_ = "notification-row")>(
                span<(class_ = "notice-icon gold")>{"◈"},
                div_<(class_ = "notification-row-content")>(
                    div_<(class_ = "notification-row-heading")>(strong<>{"Target mingguan tercapai"}, StatusBadge("Kinerja", "gold")),
                    p<>{"Cabang Dago telah mencapai 104% dari target nilai transaksi mingguan."},
                    small<>{"Kemarin, 15:00 · Kinerja"}
                ),
                a<(class_ = "notification-action", href = "demo/performance", hx_get = "demo/performance", hx_target = "#app-shell", hx_swap = "outerHTML", aria_label = "Lihat kinerja")>{"→"}
            )
        ),
        div_<(class_ = "notification-footer")>(
            span<(class_ = "live-pulse")>{},
            "Notifikasi real-time ditampilkan dari koneksi demo. Tidak ada perubahan yang disimpan."
        )
    );

    return AppShell("notifications", "Notifikasi", "Pembaruan operasional seluruh cabang", content, currentRole);
}
