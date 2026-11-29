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

// GET demo/attendance/calendar
std::string AttendanceCalendar(std::string currentRole) {
    using namespace mup::html;

    auto content = div_<>(
        div_<(class_ = "page-title-row")>(
            div_<>(
                span<(class_ = "eyebrow")>{"KEHADIRAN · KALENDER"},
                h2<(class_ = "page-heading")>{"Kalender absensi"},
                p<(class_ = "page-lead")>{"Rekap kehadiran dan jadwal tim cabang Bandung — Dago."}
            ),
            a<(class_    = "btn secondary",
               href      = "demo/attendance",
               hx_get    = "demo/attendance",
               hx_target = "#app-shell",
               hx_swap   = "outerHTML")>{"← Kembali ke absensi"}
        ),
        div_<(class_ = "calendar-toolbar")>(
            div_<(class_ = "calendar-month")>(
                button<(
                    class_     = "btn ghost",
                    type       = "button",
                    aria_label = "Bulan sebelumnya",
                    hx_get     = "demo/attendance/calendar?month=2026-10",
                    hx_target  = "#app-shell",
                    hx_swap    = "outerHTML"
                )>{"‹"},
                div_<>(
                    h3<(id = "calendar-month-title")>{"November 2026"},
                    small<(id = "calendar-scope-summary")>{"Cakupan sesuai akun demo"}
                ),
                button<(
                    class_     = "btn ghost",
                    type       = "button",
                    aria_label = "Bulan berikutnya",
                    hx_get     = "demo/attendance/calendar?month=2026-12",
                    hx_target  = "#app-shell",
                    hx_swap    = "outerHTML"
                )>{"›"}
            ),
            div_<(class_ = "calendar-legend")>(
                span<>(i<(class_ = "calendar-dot present-dot")>{}, "Hadir"),
                span<>(i<(class_ = "calendar-dot late-dot")>{}, "Terlambat"),
                span<>(i<(class_ = "calendar-dot absent-dot")>{}, "Absen"),
                span<>(i<(class_ = "calendar-dot leave-dot")>{}, "Cuti"),
                span<>(i<(class_ = "calendar-dot holiday-dot")>{}, "— Libur")
            )
        ),
        div_<(id = "management-calendar-filters", class_ = "calendar-scope-filters role-management-only")>(
            div_<(class_ = "field")>(
                label<(for_ = "attendance-branch-filter")>{"Cabang"},
                mup::html::select<(id = "attendance-branch-filter", class_ = "select")>(
                    option<(value = "all")>{"Semua cabang"},
                    option<(value = "BDG-DAGO")>{"Bandung — Dago"},
                    option<(value = "BDG-BUAHBATU")>{"Bandung — Buah Batu"},
                    option<(value = "BDG-ANTAPANI")>{"Bandung — Antapani"},
                    option<(value = "BDG-CIMAHI")>{"Cimahi"}
                )
            ),
            div_<(class_ = "field")>(
                label<(for_ = "attendance-employee-filter")>{"Karyawan"},
                mup::html::select<(id = "attendance-employee-filter", class_ = "select")>(
                    option<(value = "all")>{"Semua karyawan"}
                )
            ),
            div_<(class_ = "field")>(
                label<(for_ = "attendance-role-filter")>{"Peran"},
                mup::html::select<(id = "attendance-role-filter", class_ = "select")>(
                    option<(value = "all")>{"Semua peran"},
                    option<(value = "Branch Staff")>{"Branch Staff"},
                    option<(value = "Branch Leader")>{"Branch Leader"},
                    option<(value = "Management")>{"Management"}
                )
            )
        ),
        div_<(id = "leader-calendar-filters", class_ = "calendar-scope-filters role-leader-only")>(div_<(class_ = "field")>(
            label<(for_ = "leader-attendance-employee")>{"Branch Staff di cabang"},
            mup::html::select<(id = "leader-attendance-employee", class_ = "select")>(
                option<(value = "all")>{"Semua Branch Staff"}
            )
        )),
        div_<(id = "calendar-view", class_ = "grid calendar-layout")>(
            section<(class_ = "card calendar-card")>(
                div_<(class_ = "calendar-weekdays")>(
                    span<>{"Min"}, span<>{"Sen"}, span<>{"Sel"}, span<>{"Rab"}, span<>{"Kam"}, span<>{"Jum"}, span<>{"Sab"}
                ),
                div_<(id = "attendance-calendar-grid", class_ = "calendar-grid")>(
                    button<(
                        class_    = "calendar-day weekend",
                        type      = "button",
                        hx_get    = "demo/attendance/day/2026-11-01",
                        hx_target = "#selected-day",
                        hx_swap   = "innerHTML"
                    )>(time_<>{"1"}, span<(class_ = "day-status holiday")>{"— Libur"}),
                    button<(
                        class_    = "calendar-day",
                        type      = "button",
                        hx_get    = "demo/attendance/day/2026-11-02",
                        hx_target = "#selected-day",
                        hx_swap   = "innerHTML"
                    )>(time_<>{"2"}, span<(class_ = "day-status recorded")>{"✓ Hadir"}),
                    button<(
                        class_    = "calendar-day",
                        type      = "button",
                        hx_get    = "demo/attendance/day/2026-11-03",
                        hx_target = "#selected-day",
                        hx_swap   = "innerHTML"
                    )>(time_<>{"3"}, span<(class_ = "day-status recorded")>{"✓ Terlambat"}),
                    button<(
                        class_    = "calendar-day",
                        type      = "button",
                        hx_get    = "demo/attendance/day/2026-11-04",
                        hx_target = "#selected-day",
                        hx_swap   = "innerHTML"
                    )>(time_<>{"4"}, span<(class_ = "day-status recorded")>{"✓ Hadir"}),
                    button<(
                        class_    = "calendar-day",
                        type      = "button",
                        hx_get    = "demo/attendance/day/2026-11-05",
                        hx_target = "#selected-day",
                        hx_swap   = "innerHTML"
                    )>(time_<>{"5"}, span<(class_ = "day-status recorded")>{"✓ Terlambat"}),
                    button<(
                        class_    = "calendar-day",
                        type      = "button",
                        hx_get    = "demo/attendance/day/2026-11-06",
                        hx_target = "#selected-day",
                        hx_swap   = "innerHTML"
                    )>(time_<>{"6"}, span<(class_ = "day-status recorded")>{"✓ Hadir"}),
                    button<(
                        class_    = "calendar-day weekend",
                        type      = "button",
                        hx_get    = "demo/attendance/day/2026-11-07",
                        hx_target = "#selected-day",
                        hx_swap   = "innerHTML"
                    )>(time_<>{"7"}, span<(class_ = "day-status weekend-mark")>{"— Tidak dijadwalkan"}),
                    button<(
                        class_    = "calendar-day weekend",
                        type      = "button",
                        hx_get    = "demo/attendance/day/2026-11-08",
                        hx_target = "#selected-day",
                        hx_swap   = "innerHTML"
                    )>(time_<>{"8"}, span<(class_ = "day-status holiday")>{"— Libur"}),
                    button<(
                        class_    = "calendar-day",
                        type      = "button",
                        hx_get    = "demo/attendance/day/2026-11-09",
                        hx_target = "#selected-day",
                        hx_swap   = "innerHTML"
                    )>(time_<>{"9"}, span<(class_ = "day-status recorded")>{"✓ Hadir"}),
                    button<(
                        class_    = "calendar-day",
                        type      = "button",
                        hx_get    = "demo/attendance/day/2026-11-10",
                        hx_target = "#selected-day",
                        hx_swap   = "innerHTML"
                    )>(time_<>{"10"}, span<(class_ = "day-status recorded")>{"✓ Terlambat"}),
                    button<(
                        class_    = "calendar-day",
                        type      = "button",
                        hx_get    = "demo/attendance/day/2026-11-11",
                        hx_target = "#selected-day",
                        hx_swap   = "innerHTML"
                    )>(time_<>{"11"}, span<(class_ = "day-status recorded")>{"✓ Hadir"}),
                    button<(
                        class_    = "calendar-day",
                        type      = "button",
                        hx_get    = "demo/attendance/day/2026-11-12",
                        hx_target = "#selected-day",
                        hx_swap   = "innerHTML"
                    )>(time_<>{"12"}, span<(class_ = "day-status absent")>{"Izin"}),
                    button<(
                        class_    = "calendar-day",
                        type      = "button",
                        hx_get    = "demo/attendance/day/2026-11-13",
                        hx_target = "#selected-day",
                        hx_swap   = "innerHTML"
                    )>(time_<>{"13"}, span<(class_ = "day-status recorded")>{"✓ Hadir"}),
                    button<(
                        class_    = "calendar-day weekend",
                        type      = "button",
                        hx_get    = "demo/attendance/day/2026-11-14",
                        hx_target = "#selected-day",
                        hx_swap   = "innerHTML"
                    )>(time_<>{"14"}, span<(class_ = "day-status weekend-mark")>{"— Tidak dijadwalkan"}),
                    button<(
                        class_    = "calendar-day weekend",
                        type      = "button",
                        hx_get    = "demo/attendance/day/2026-11-15",
                        hx_target = "#selected-day",
                        hx_swap   = "innerHTML"
                    )>(time_<>{"15"}, span<(class_ = "day-status holiday")>{"— Libur"}),
                    button<(
                        class_    = "calendar-day",
                        type      = "button",
                        hx_get    = "demo/attendance/day/2026-11-16",
                        hx_target = "#selected-day",
                        hx_swap   = "innerHTML"
                    )>(time_<>{"16"}, span<(class_ = "day-status recorded")>{"✓ Terlambat"}),
                    button<(
                        class_    = "calendar-day",
                        type      = "button",
                        hx_get    = "demo/attendance/day/2026-11-17",
                        hx_target = "#selected-day",
                        hx_swap   = "innerHTML"
                    )>(time_<>{"17"}, span<(class_ = "day-status recorded")>{"✓ Hadir"}),
                    button<(
                        class_    = "calendar-day",
                        type      = "button",
                        hx_get    = "demo/attendance/day/2026-11-18",
                        hx_target = "#selected-day",
                        hx_swap   = "innerHTML"
                    )>(time_<>{"18"}, span<(class_ = "day-status recorded")>{"✓ Hadir"}),
                    button<(
                        class_    = "calendar-day",
                        type      = "button",
                        hx_get    = "demo/attendance/day/2026-11-19",
                        hx_target = "#selected-day",
                        hx_swap   = "innerHTML"
                    )>(time_<>{"19"}, span<(class_ = "day-status absent")>{"✕ 1 absen"}),
                    button<(
                        class_    = "calendar-day",
                        type      = "button",
                        hx_get    = "demo/attendance/day/2026-11-20",
                        hx_target = "#selected-day",
                        hx_swap   = "innerHTML"
                    )>(time_<>{"20"}, span<(class_ = "day-status recorded")>{"✓ Hadir"}),
                    button<(
                        class_    = "calendar-day weekend",
                        type      = "button",
                        hx_get    = "demo/attendance/day/2026-11-21",
                        hx_target = "#selected-day",
                        hx_swap   = "innerHTML"
                    )>(time_<>{"21"}, span<(class_ = "day-status weekend-mark")>{"— Tidak dijadwalkan"}),
                    button<(
                        class_    = "calendar-day weekend",
                        type      = "button",
                        hx_get    = "demo/attendance/day/2026-11-22",
                        hx_target = "#selected-day",
                        hx_swap   = "innerHTML"
                    )>(time_<>{"22"}, span<(class_ = "day-status holiday")>{"— Libur"}),
                    button<(
                        class_    = "calendar-day",
                        type      = "button",
                        hx_get    = "demo/attendance/day/2026-11-23",
                        hx_target = "#selected-day",
                        hx_swap   = "innerHTML"
                    )>(time_<>{"23"}, span<(class_ = "day-status recorded")>{"✓ Hadir"}),
                    button<(
                        class_    = "calendar-day",
                        type      = "button",
                        hx_get    = "demo/attendance/day/2026-11-24",
                        hx_target = "#selected-day",
                        hx_swap   = "innerHTML"
                    )>(time_<>{"24"}, span<(class_ = "day-status recorded")>{"✓ Terlambat"}),
                    button<(
                        class_    = "calendar-day",
                        type      = "button",
                        hx_get    = "demo/attendance/day/2026-11-25",
                        hx_target = "#selected-day",
                        hx_swap   = "innerHTML"
                    )>(time_<>{"25"}, span<(class_ = "day-status recorded")>{"✓ Hadir"}),
                    button<(
                        class_    = "calendar-day",
                        type      = "button",
                        hx_get    = "demo/attendance/day/2026-11-26",
                        hx_target = "#selected-day",
                        hx_swap   = "innerHTML"
                    )>(time_<>{"26"}, span<(class_ = "day-status leave")>{"Cuti"}),
                    button<(
                        class_    = "calendar-day selected-day",
                        type      = "button",
                        hx_get    = "demo/attendance/day/2026-11-27",
                        hx_target = "#selected-day",
                        hx_swap   = "innerHTML"
                    )>(time_<>{"27"},
                       span<(class_ = "day-status recorded")>{"✓ Terlambat"},
                       span<(class_ = "today-tag")>{"HARI INI"}),
                    button<(
                        class_    = "calendar-day weekend",
                        type      = "button",
                        hx_get    = "demo/attendance/day/2026-11-28",
                        hx_target = "#selected-day",
                        hx_swap   = "innerHTML"
                    )>(time_<>{"28"}, span<(class_ = "day-status weekend-mark")>{"— Tidak dijadwalkan"}),
                    button<(
                        class_    = "calendar-day weekend",
                        type      = "button",
                        hx_get    = "demo/attendance/day/2026-11-29",
                        hx_target = "#selected-day",
                        hx_swap   = "innerHTML"
                    )>(time_<>{"29"}, span<(class_ = "day-status holiday")>{"— Libur"}),
                    button<(
                        class_    = "calendar-day",
                        type      = "button",
                        hx_get    = "demo/attendance/day/2026-11-30",
                        hx_target = "#selected-day",
                        hx_swap   = "innerHTML"
                    )>(time_<>{"30"}, span<(class_ = "day-status recorded")>{"✓ Hadir"}),
                    div_<(class_ = "calendar-day calendar-blank")>{},
                    div_<(class_ = "calendar-day calendar-blank")>{},
                    div_<(class_ = "calendar-day calendar-blank")>{},
                    div_<(class_ = "calendar-day calendar-blank")>{},
                    div_<(class_ = "calendar-day calendar-blank")>{}
                )
            ),
            aside<(id = "selected-day", class_ = "card selected-day-panel")>(
                header<(class_ = "card-head")>(
                    div_<>(span<(class_ = "eyebrow")>{"JUMAT"}, h3<>{"27 November 2026"}),
                    span<(class_ = "spacer")>{},
                    StatusBadge("Hari ini", "blue")
                ),
                div_<(class_ = "card-body")>(
                    div_<(class_ = "day-summary-stats")>(
                        div_<>(
                            strong<>{
                                currentRole == "Branch Staff"    ? "1"
                                : currentRole == "Branch Leader" ? "10"
                                                                 : "84"
                            },
                            small<>{"Hadir"}
                        ),
                        div_<>(
                            strong<(class_ = "amber-text")>{
                                currentRole == "Branch Staff"    ? "0"
                                : currentRole == "Branch Leader" ? "2"
                                                                 : "6"
                            },
                            small<>{"Terlambat"}
                        ),
                        div_<>(
                            strong<(class_ = "blue-text")>{
                                currentRole == "Branch Staff"    ? "0"
                                : currentRole == "Branch Leader" ? "1"
                                                                 : "8"
                            },
                            small<>{"Cuti / izin"}
                        )
                    ),
                    h4<(class_ = "panel-subhead")>{"Ringkasan karyawan"},
                    div_<(class_ = "schedule-list")>(
                        div_<(class_ = "schedule-item branch-team-record")>(
                            span<(class_ = "avatar avatar-small")>{"NP"},
                            div_<>(strong<>{"Nadia Putri"}, small<>{"08:42 – 17:12"}),
                            StatusBadge("Hadir", "green")
                        ),
                        div_<(class_ = "schedule-item role-own-record")>(
                            span<(class_ = "avatar avatar-small avatar-blue")>{"RA"},
                            div_<>(strong<>{"Rani Amelia"}, small<>{"08:57 – Sedang bekerja"}),
                            StatusBadge("Hadir", "green")
                        ),
                        div_<(class_ = "schedule-item branch-team-record")>(
                            span<(class_ = "avatar avatar-small avatar-violet")>{"DS"},
                            div_<>(strong<>{"Dimas Saputra"}, small<>{"09:08 – Sedang bekerja"}),
                            StatusBadge("Terlambat", "amber")
                        ),
                        div_<(class_ = "schedule-item branch-team-record")>(
                            span<(class_ = "avatar avatar-small avatar-rose")>{"AL"},
                            div_<>(strong<>{"Ayu Lestari"}, small<>{"Cuti tahunan"}),
                            StatusBadge("Cuti", "blue")
                        ),
                        div_<(class_ = "schedule-item branch-team-record")>(
                            span<(class_ = "avatar avatar-small avatar-green")>{"RF"},
                            div_<>(strong<>{"Rizky Firmansyah"}, small<>{"08:49 – 17:04"}),
                            StatusBadge("Hadir", "green")
                        ),
                        div_<(class_ = "schedule-item role-leader-record")>(
                            span<(class_ = "avatar avatar-small avatar-blue")>{"BS"},
                            div_<>(strong<>{"Budi Santoso"}, small<>{"Branch Leader · 08:31"}),
                            StatusBadge("Hadir", "green")
                        ),
                        div_<(class_ = "schedule-item management-record")>(
                            span<(class_ = "avatar avatar-small avatar-amber")>{"MP"},
                            div_<>(strong<>{"Mira Pratama"}, small<>{"Management · Kantor pusat"}),
                            StatusBadge("Hadir", "green")
                        ),
                        div_<(class_ = "schedule-item other-branch-record role-leader-record")>(
                            span<(class_ = "avatar avatar-small avatar-gold")>{"LP"},
                            div_<>(strong<>{"Lina Permata"}, small<>{"Branch Leader · Buah Batu"}),
                            StatusBadge("Hadir", "green")
                        ),
                        div_<(class_ = "schedule-item other-branch-record branch-team-record")>(
                            span<(class_ = "avatar avatar-small avatar-rose")>{"AH"},
                            div_<>(strong<>{"Arif Hidayat"}, small<>{"Branch Staff · Buah Batu"}),
                            StatusBadge("Hadir", "green")
                        ),
                        div_<(class_ = "schedule-item other-branch-record role-leader-record")>(
                            span<(class_ = "avatar avatar-small avatar-violet")>{"DK"},
                            div_<>(strong<>{"Dedi Kurniawan"}, small<>{"Branch Leader · Antapani"}),
                            StatusBadge("Hadir", "green")
                        ),
                        div_<(class_ = "schedule-item other-branch-record branch-team-record")>(
                            span<(class_ = "avatar avatar-small avatar-green")>{"NP"},
                            div_<>(strong<>{"Nisa Putri"}, small<>{"Branch Staff · Antapani"}),
                            StatusBadge("Terlambat", "amber")
                        )
                    ),
                    a<(class_    = "btn secondary block",
                       href      = "demo/attendance/day/2026-11-27",
                       hx_get    = "demo/attendance/day/2026-11-27",
                       hx_target = "#selected-day",
                       hx_swap   = "innerHTML")>{"Lihat detail harian"}
                )
            )
        ),
        div_<(class_ = "calendar-note")>(
            span<>{"ℹ"}, " Data kalender merupakan simulasi presentasi. Libur mingguan ditandai sesuai jadwal cabang."
        )
    );

    return AppShell("calendar", "Kalender Absensi", "Rekap kehadiran bulanan dan detail harian", content, currentRole);
}
