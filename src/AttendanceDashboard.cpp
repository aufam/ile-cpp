#include <mup/html.h>

#include <string>

std::string AppShell(std::string currentPage, std::string pageTitle, std::string subtitle, std::string pageContent, std::string currentRole = "Branch Staff");
std::string StatCard(std::string label, std::string value, std::string detail, std::string icon, std::string tone);
std::string StatusBadge(std::string label, std::string tone);

// GET demo/attendance
std::string AttendanceDashboard(std::string currentRole) {
    using namespace mup::html;

    auto content = div_<>(
        div_<(class_ = "page-title-row")>(
            div_<>(
                span<(class_ = "eyebrow")>{"KEHADIRAN · JUMAT, 27 NOVEMBER 2026"},
                h2<(class_ = "page-heading")>{"Absensi karyawan"},
                p<(class_ = "page-lead")>{"Pantau kehadiran tim dan lokasi check-in cabang secara ringkas."}
            ),
            div_<(class_ = "action-row")>(
                a<(class_ = "btn secondary", href = "demo/attendance/calendar", hx_get = "demo/attendance/calendar", hx_target = "#app-shell", hx_swap = "outerHTML")>{"▦ Kalender"},
                a<(class_ = "btn primary", href = "demo/attendance/face", hx_get = "demo/attendance/face", hx_target = "#app-shell", hx_swap = "outerHTML")>{"◎ Absensi Wajah"}
            )
        ),
        div_<(class_ = "grid stats-4")>(
            StatCard("Hadir hari ini", currentRole == "Management" ? "94 / 100" : currentRole == "Branch Leader" ? "11 / 12" : "1 / 1", "Cakupan sesuai peran dan cabang", "✓", ""),
            StatCard("Tepat waktu", currentRole == "Management" ? "82" : currentRole == "Branch Leader" ? "09" : "1", "Check-in sebelum jadwal", "◷", ""),
            StatCard("Terlambat", currentRole == "Management" ? "06" : currentRole == "Branch Leader" ? "02" : "0", "Rekap shift terjadwal", "!", "gold"),
            StatCard("Cuti / izin", currentRole == "Management" ? "08" : currentRole == "Branch Leader" ? "01" : "0", "Status hari kerja", "▤", "")
        ),
        div_<(class_ = "grid two attendance-overview")>(
            section<(class_ = "card")>(
                header<(class_ = "card-head")>(
                    div_<>(h3<>{"Lokasi kehadiran"}, p<(class_ = "muted")>{"Titik check-in hari ini · Bandung Dago"}),
                    span<(class_ = "spacer")>{},
                    span<(class_ = "pill live")>(span<(class_ = "dot")>{}, "11 lokasi demo")
                ),
                div_<(class_ = "card-body")>(
                    div_<(class_ = "attendance-map large-map")>(
                        span<(class_ = "map-road road-one")>{},
                        span<(class_ = "map-road road-two")>{},
                        span<(class_ = "map-road road-three")>{},
                        span<(class_ = "map-road road-four")>{},
                        span<(class_ = "map-park")>{"TAMAN CIKAPAYANG"},
                        span<(class_ = "map-pin pin-one", title_ = "Nadia Putri · 08:42 · tepat waktu")>{"●"},
                        span<(class_ = "map-pin pin-two late-pin", title_ = "Dimas Saputra · 09:08 · terlambat")>{"●"},
                        span<(class_ = "map-pin pin-three", title_ = "Rani Amelia · 08:57 · tepat waktu")>{"●"},
                        span<(class_ = "map-pin pin-four", title_ = "Rizky Firmansyah · 08:49 · tepat waktu")>{"●"},
                        div_<(class_ = "map-caption")>(
                            span<(class_ = "map-caption-icon")>{"⌖"},
                            span<>(strong<>{"ILE Bandung — Dago"}, small<>{"Jl. Ir. H. Juanda No. 88 · Bandung"})
                        )
                    ),
                    div_<(class_ = "location-note")>(
                        span<>{"⌖"},
                        " Lokasi bersifat demonstrasi. Check-in mencatat koordinat perangkat setelah persetujuan karyawan."
                    )
                )
            ),
            section<(class_ = "card")>(
                header<(class_ = "card-head")>(
                    h3<>{"Jadwal hari ini"},
                    span<(class_ = "spacer")>{},
                    a<(href = "demo/attendance/calendar", hx_get = "demo/attendance/calendar", hx_target = "#app-shell", hx_swap = "outerHTML")>{"Kalender →"}
                ),
                div_<(class_ = "card-body schedule-list")>(
                    div_<(class_ = "schedule-item branch-team-record")>(
                        span<(class_ = "avatar avatar-small")>{"NP"},
                        div_<>(strong<>{"Nadia Putri"}, small<>{"Branch Staff · Check-in 08:42"}),
                        StatusBadge("Hadir", "green")
                    ),
                    div_<(class_ = "schedule-item role-own-record")>(
                        span<(class_ = "avatar avatar-small avatar-blue")>{"RA"},
                        div_<>(strong<>{"Rani Amelia"}, small<>{"Branch Staff · Check-in 08:57"}),
                        StatusBadge("Hadir", "green")
                    ),
                    div_<(class_ = "schedule-item branch-team-record")>(
                        span<(class_ = "avatar avatar-small avatar-violet")>{"DS"},
                        div_<>(strong<>{"Dimas Saputra"}, small<>{"Branch Staff · Check-in 09:08"}),
                        StatusBadge("Terlambat", "amber")
                    ),
                    div_<(class_ = "schedule-item branch-team-record")>(
                        span<(class_ = "avatar avatar-small avatar-rose")>{"AL"},
                        div_<>(strong<>{"Ayu Lestari"}, small<>{"Branch Staff · Tidak dijadwalkan"}),
                        StatusBadge("Cuti", "blue")
                    ),
                    div_<(class_ = "schedule-item branch-team-record")>(
                        span<(class_ = "avatar avatar-small avatar-green")>{"RF"},
                        div_<>(strong<>{"Rizky Firmansyah"}, small<>{"Branch Staff · Check-in 08:49"}),
                        StatusBadge("Hadir", "green")
                    ),
                    div_<(class_ = "schedule-item role-leader-record")>(
                        span<(class_ = "avatar avatar-small avatar-violet")>{"BS"},
                        div_<>(strong<>{"Budi Santoso"}, small<>{"Branch Leader · Check-in 08:31"}),
                        StatusBadge("Hadir", "green")
                    ),
                    div_<(class_ = "schedule-item management-record")>(
                        span<(class_ = "avatar avatar-small avatar-amber")>{"MP"},
                        div_<>(strong<>{"Mira Pratama"}, small<>{"Management · Kantor pusat 08:12"}),
                        StatusBadge("Hadir", "green")
                    )
                )
            )
        ),
        section<(class_ = "card attendance-table-card")>(
            header<(class_ = "card-head")>(
                div_<>(h3<>{"Daftar kehadiran"}, p<(class_ = "muted")>{"Lokasi dan jam kerja karyawan cabang"}),
                span<(class_ = "spacer")>{},
                form<>(
                    (
                        hx_get = "demo/attendance",
                        hx_target = "#attendance-table",
                        hx_trigger = "input changed delay:300ms, change",
                        class_ = "attendance-search"
                    ),
                    input<(class_ = "input", type = "search", name_ = "q", placeholder = "Cari karyawan…", aria_label = "Cari karyawan")>
                )
            ),
            div_<(id = "attendance-table", class_ = "table-wrap")>(
                table<(class_ = "tbl")>(
                    thead<>(tr<>(th<>{"Karyawan"}, th<>{"Check-in"}, th<>{"Check-out"}, th<>{"Lokasi"}, th<>{"Jam kerja"}, th<>{"Status"})),
                    tbody<>(
                        tr<(class_ = "branch-team-record")>(mup::RuntimeAttr{"data-id=\"EMP-024\""}, td<>(strong<>{"Nadia Putri"}, small<(class_ = "table-sub")>{"Branch Staff"}), td<>{"08:42 WIB"}, td<>{"17:12 WIB"}, td<>{"Dago · 40m"}, td<>{"8j 30m"}, td<>(StatusBadge("Hadir", "green"))),
                        tr<(class_ = "role-own-record")>(mup::RuntimeAttr{"data-id=\"EMP-018\""}, td<>(strong<>{"Rani Amelia"}, small<(class_ = "table-sub")>{"Branch Staff"}), td<>{"08:57 WIB"}, td<>{"—"}, td<>{"Dago · 15m"}, td<>{"Sedang bekerja"}, td<>(StatusBadge("Hadir", "green"))),
                        tr<(class_ = "branch-team-record")>(mup::RuntimeAttr{"data-id=\"EMP-031\""}, td<>(strong<>{"Dimas Saputra"}, small<(class_ = "table-sub")>{"Branch Staff"}), td<>{"09:08 WIB"}, td<>{"—"}, td<>{"Dago · 62m"}, td<>{"Sedang bekerja"}, td<>(StatusBadge("Terlambat", "amber"))),
                        tr<(class_ = "branch-team-record")>(mup::RuntimeAttr{"data-id=\"EMP-012\""}, td<>(strong<>{"Rizky Firmansyah"}, small<(class_ = "table-sub")>{"Branch Staff"}), td<>{"08:49 WIB"}, td<>{"17:04 WIB"}, td<>{"Dago · 8m"}, td<>{"8j 15m"}, td<>(StatusBadge("Hadir", "green"))),
                        tr<(class_ = "branch-team-record")>(mup::RuntimeAttr{"data-id=\"EMP-026\""}, td<>(strong<>{"Ayu Lestari"}, small<(class_ = "table-sub")>{"Branch Staff"}), td<>{"—"}, td<>{"—"}, td<>{"—"}, td<>{"Cuti tahunan"}, td<>(StatusBadge("Cuti", "blue"))),
                        tr<(class_ = "branch-team-record")>(mup::RuntimeAttr{"data-id=\"EMP-038\""}, td<>(strong<>{"Fikri Ramadhan"}, small<(class_ = "table-sub")>{"Branch Staff"}), td<>{"09:12 WIB"}, td<>{"—"}, td<>{"Dago · 21m"}, td<>{"Sedang bekerja"}, td<>(StatusBadge("Terlambat", "amber"))),
                        tr<(class_ = "role-leader-record")>(mup::RuntimeAttr{"data-id=\"EMP-001\""}, td<>(strong<>{"Budi Santoso"}, small<(class_ = "table-sub")>{"Branch Leader"}), td<>{"08:31 WIB"}, td<>{"—"}, td<>{"Dago · 5m"}, td<>{"Sedang bekerja"}, td<>(StatusBadge("Hadir", "green"))),
                        tr<(class_ = "management-record")>(mup::RuntimeAttr{"data-id=\"EMP-100\""}, td<>(strong<>{"Mira Pratama"}, small<(class_ = "table-sub")>{"Management"}), td<>{"08:12 WIB"}, td<>{"—"}, td<>{"Kantor pusat"}, td<>{"Sedang bekerja"}, td<>(StatusBadge("Hadir", "green"))),
                        tr<(class_ = "other-branch-record role-leader-record")>(mup::RuntimeAttr{"data-id=\"EMP-040\""}, td<>(strong<>{"Lina Permata"}, small<(class_ = "table-sub")>{"Branch Leader"}), td<>{"08:44 WIB"}, td<>{"—"}, td<>{"Buah Batu"}, td<>{"Sedang bekerja"}, td<>(StatusBadge("Hadir", "green"))),
                        tr<(class_ = "other-branch-record branch-team-record")>(mup::RuntimeAttr{"data-id=\"EMP-046\""}, td<>(strong<>{"Arif Hidayat"}, small<(class_ = "table-sub")>{"Branch Staff"}), td<>{"08:50 WIB"}, td<>{"—"}, td<>{"Buah Batu"}, td<>{"Sedang bekerja"}, td<>(StatusBadge("Hadir", "green"))),
                        tr<(class_ = "other-branch-record role-leader-record")>(mup::RuntimeAttr{"data-id=\"EMP-041\""}, td<>(strong<>{"Dedi Kurniawan"}, small<(class_ = "table-sub")>{"Branch Leader"}), td<>{"08:46 WIB"}, td<>{"—"}, td<>{"Antapani"}, td<>{"Sedang bekerja"}, td<>(StatusBadge("Hadir", "green"))),
                        tr<(class_ = "other-branch-record branch-team-record")>(mup::RuntimeAttr{"data-id=\"EMP-052\""}, td<>(strong<>{"Nisa Putri"}, small<(class_ = "table-sub")>{"Branch Staff"}), td<>{"09:03 WIB"}, td<>{"—"}, td<>{"Antapani"}, td<>{"Sedang bekerja"}, td<>(StatusBadge("Terlambat", "amber")))
                    )
                )
            ),
            div_<(class_ = "table-summary")>(
                "Data diperbarui otomatis saat karyawan check-in atau check-out.",
                span<(class_ = "spacer")>{},
                a<(href = "demo/attendance/history", hx_get = "demo/attendance/history", hx_target = "#attendance-table", hx_swap = "innerHTML")>{"Riwayat absensi →"}
            )
        ),
        div_<>((class_ = "loading-block", hidden), span<(class_ = "spinner lg")>{}, "Memperbarui data absensi…")
    );

    return AppShell("attendance", "Absensi", "Kehadiran dan aktivitas tim cabang", content, currentRole);
}
