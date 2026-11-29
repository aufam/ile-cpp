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

// GET demo/performance
std::string PerformanceDashboard(std::string currentRole) {
    using namespace mup::html;

    auto content = div_<>(
        div_<(class_ = "page-title-row")>(
            div_<>(
                span<(class_ = "eyebrow")>{"KINERJA TIM · NOVEMBER 2026"},
                h2<(class_ = "page-heading")>{"Kinerja karyawan"},
                p<(class_ = "page-lead")>{"Apresiasi hasil kerja tim berdasarkan transaksi, produktivitas, dan kehadiran."}
            ),
            form<>(
                (class_     = "date-range-form",
                 hx_get     = "demo/performance",
                 hx_target  = "#performance-results",
                 hx_trigger = "change"),
                label<(for_ = "performance-period")>{"Periode"},
                select_<(id = "performance-period", class_ = "select", name_ = "period")>(
                    option<(value = "month", selected)>{"Bulan ini"},
                    option<(value = "quarter")>{"Kuartal ini"},
                    option<(value = "year")>{"Tahun ini"}
                )
            )
        ),
        div_<(id = "management-performance-filters", class_ = "performance-scope-filters role-management-only")>(
            div_<(class_ = "field")>(
                label<(for_ = "performance-branch-filter")>{"Cabang"},
                select_<(id = "performance-branch-filter", class_ = "select")>(
                    option<(value = "all")>{"Semua cabang"},
                    option<(value = "BDG-DAGO")>{"Bandung — Dago"},
                    option<(value = "BDG-BUAHBATU")>{"Bandung — Buah Batu"},
                    option<(value = "BDG-ANTAPANI")>{"Bandung — Antapani"},
                    option<(value = "BDG-CIMAHI")>{"Cimahi"}
                )
            ),
            div_<(class_ = "field")>(
                label<(for_ = "performance-role-filter")>{"Peran"},
                select_<(id = "performance-role-filter", class_ = "select")>(
                    option<(value = "all")>{"Semua peran"},
                    option<(value = "Branch Staff")>{"Branch Staff"},
                    option<(value = "Branch Leader")>{"Branch Leader"},
                    option<(value = "Management")>{"Management"}
                )
            ),
            div_<(class_ = "field")>(
                label<(for_ = "management-performance-employee")>{"Karyawan"},
                select_<(id = "management-performance-employee", class_ = "select")>(option<(value = "all")>{"Semua karyawan"})
            )
        ),
        div_<(id = "leader-performance-filters", class_ = "performance-scope-filters role-leader-only")>(div_<(class_ = "field")>(
            label<(for_ = "leader-performance-employee")>{"Branch Staff di cabang"},
            select_<(id = "leader-performance-employee", class_ = "select")>(option<(value = "all")>{"Tim cabang"})
        )),
        div_<(class_ = "grid stats-4")>(
            div_<(class_ = "stat-card")>(
                span<(class_ = "k")>{"Nilai transaksi"},
                strong<(class_ = "v")>{
                    currentRole == "Management"      ? "Rp 1,42 M"
                    : currentRole == "Branch Leader" ? "Rp 847 jt"
                                                     : "Rp 242,6 jt"
                },
                small<>{"Periode November 2026"}
            ),
            div_<(class_ = "stat-card gold")>(
                span<(class_ = "k")>{"Transaksi selesai"},
                strong<(class_ = "v")>{
                    currentRole == "Management"      ? "1.248"
                    : currentRole == "Branch Leader" ? "312"
                                                     : "84"
                },
                small<>{"Kinerja sesuai cakupan role"}
            ),
            div_<(class_ = "stat-card")>(
                span<(class_ = "k")>{"Kehadiran rata-rata"},
                strong<(class_ = "v")>{
                    currentRole == "Management"      ? "94,8%"
                    : currentRole == "Branch Leader" ? "96,4%"
                                                     : "97,1%"
                },
                small<>{"Target cabang 95%"}
            ),
            div_<(class_ = "stat-card")>(
                span<(class_ = "k")>{"Produktivitas"},
                strong<(class_ = "v")>{
                    currentRole == "Management"      ? "89 / 100"
                    : currentRole == "Branch Leader" ? "90 / 100"
                                                     : "87 / 100"
                },
                small<>{"Ringkasan November"}
            )
        ),
        div_<(id = "performance-results", class_ = "grid two performance-main")>(
            section<(class_ = "card")>(
                header<(class_ = "card-head")>(
                    div_<>(h3<>{"Tren nilai transaksi"}, p<(class_ = "muted")>{"Performa penjualan selama 4 minggu terakhir"}),
                    span<(class_ = "spacer")>{},
                    StatusBadge("Naik 16,8%", "green")
                ),
                div_<(class_ = "card-body")>(
                    div_<(class_ = "performance-chart")>(
                        div_<(class_ = "chart-grid-lines")>(
                            span<>{"Rp 400 jt"}, span<>{"Rp 300 jt"}, span<>{"Rp 200 jt"}, span<>{"Rp 100 jt"}
                        ),
                        div_<(class_ = "performance-columns")>(
                            div_<(class_ = "performance-week")>(span<(class_ = "performance-bar h44")>{}, small<>{"M1"}),
                            div_<(class_ = "performance-week")>(span<(class_ = "performance-bar h61")>{}, small<>{"M2"}),
                            div_<(class_ = "performance-week")>(
                                span<(class_ = "performance-bar performance-gold h73")>{}, small<>{"M3"}
                            ),
                            div_<(class_ = "performance-week")>(span<(class_ = "performance-bar h88")>{}, small<>{"M4"})
                        )
                    ),
                    div_<(class_ = "chart-legend")>(
                        span<>(i<(class_ = "legend-blue")>{}, " Nilai penjualan"),
                        span<>(i<(class_ = "legend-gold")>{}, " Target cabang")
                    )
                )
            ),
            section<(class_ = "card")>(
                header<(class_ = "card-head")>(
                    div_<>(h3<>{"Produktivitas cabang"}, p<(class_ = "muted")>{"Skor gabungan per indikator"}),
                    span<(class_ = "spacer")>{},
                    strong<(class_ = "score-large")>{"87"}
                ),
                div_<(class_ = "card-body")>(
                    div_<(class_ = "crit-row")>(
                        span<(class_ = "lbl")>{"Nilai transaksi"},
                        div_<(class_ = "track")>(span<(class_ = "fill w88")>{}),
                        span<(class_ = "sc")>{"88"}
                    ),
                    div_<(class_ = "crit-row")>(
                        span<(class_ = "lbl")>{"Target volume"},
                        div_<(class_ = "track")>(span<(class_ = "fill w82")>{}),
                        span<(class_ = "sc")>{"82"}
                    ),
                    div_<(class_ = "crit-row")>(
                        span<(class_ = "lbl")>{"Kehadiran"},
                        div_<(class_ = "track")>(span<(class_ = "fill w96")>{}),
                        span<(class_ = "sc")>{"96"}
                    ),
                    div_<(class_ = "crit-row")>(
                        span<(class_ = "lbl")>{"Kepuasan pelanggan"},
                        div_<(class_ = "track")>(span<(class_ = "fill gold-fill w84")>{}),
                        span<(class_ = "sc")>{"84"}
                    ),
                    div_<(class_ = "performance-insight")>(
                        span<>{"✦"}, "Tim Dago melewati target bulanan sebesar 8% dengan kehadiran yang konsisten."
                    )
                )
            )
        ),
        section<
            (class_ = "card performance-table-card")
        >(header<(class_ = "card-head")>(
              div_<>(h3<>{"Peringkat karyawan"}, p<(class_ = "muted")>{"Kontribusi tim cabang bulan ini"}),
              span<(class_ = "spacer")>{},
              form<>(
                  (hx_get     = "demo/performance",
                   hx_target  = "#employee-performance",
                   hx_trigger = "input changed delay:300ms",
                   class_ =
                       "attendance-search"),
                  input<(
                      class_ = "input", type = "search", name_ = "q", placeholder = "Cari karyawan…", aria_label = "Cari karyawan"
                  )>
              )
          ),
          div_<(id = "employee-performance", class_ = "table-wrap")>(table<(class_ = "tbl")>(
              thead<>(tr<>(
                  th<>{"Peringkat"}, th<>{"Karyawan"}, th<>{"Transaksi"}, th<>{"Nilai transaksi"}, th<>{"Kehadiran"}, th<>{"Skor"}
              )),
              tbody<>(
                  tr<(class_    = "click branch-team-record",
                      hx_get    = "demo/employees/EMP-024",
                      hx_target = "#modal-container",
                      hx_swap   = "innerHTML")>(
                      mup::RuntimeAttr{"data-id=\"EMP-024\""},
                      td<>(span<(class_ = "rank-medal gold-medal")>{"1"}),
                      td<>(div_<(class_ = "staff-badge-row")>(
                          span<(class_ = "avatar avatar-small")>{"NP"}, div_<>(strong<>{"Nadia Putri"}, small<>{"Branch Staff"})
                      )),
                      td<>{"112"},
                      td<(class_ = "num")>{"Rp 318.450.000"},
                      td<>(span<(class_ = "attendance-score")>{"98,2%"}),
                      td<>(strong<(class_ = "score-pill")>{"94"})
                  ),
                  tr<(class_    = "click branch-team-record",
                      hx_get    = "demo/employees/EMP-031",
                      hx_target = "#modal-container",
                      hx_swap   = "innerHTML")>(
                      mup::RuntimeAttr{"data-id=\"EMP-031\""},
                      td<>(span<(class_ = "rank-medal silver-medal")>{"2"}),
                      td<>(div_<(class_ = "staff-badge-row")>(
                          span<(class_ = "avatar avatar-small avatar-blue")>{"DS"},
                          div_<>(strong<>{"Dimas Saputra"}, small<>{"Branch Staff"})
                      )),
                      td<>{"98"},
                      td<(class_ = "num")>{"Rp 286.900.000"},
                      td<>(span<(class_ = "attendance-score")>{"95,8%"}),
                      td<>(strong<(class_ = "score-pill")>{"89"})
                  ),
                  tr<(class_    = "click role-own-record",
                      hx_get    = "demo/employees/EMP-018",
                      hx_target = "#modal-container",
                      hx_swap   = "innerHTML")>(
                      mup::RuntimeAttr{"data-id=\"EMP-018\""},
                      td<>(span<(class_ = "rank-medal bronze-medal")>{"3"}),
                      td<>(div_<(class_ = "staff-badge-row")>(
                          span<(class_ = "avatar avatar-small avatar-violet")>{"RA"},
                          div_<>(strong<>{"Rani Amelia"}, small<>{"Branch Staff"})
                      )),
                      td<>{"84"},
                      td<(class_ = "num")>{"Rp 242.650.000"},
                      td<>(span<(class_ = "attendance-score")>{"97,1%"}),
                      td<>(strong<(class_ = "score-pill")>{"87"})
                  ),
                  tr<(class_    = "click branch-team-record",
                      hx_get    = "demo/employees/EMP-012",
                      hx_target = "#modal-container",
                      hx_swap   = "innerHTML")>(
                      mup::RuntimeAttr{"data-id=\"EMP-012\""},
                      td<>(span<(class_ = "rank-medal")>{"4"}),
                      td<>(div_<(class_ = "staff-badge-row")>(
                          span<(class_ = "avatar avatar-small avatar-green")>{"RF"},
                          div_<>(strong<>{"Rizky Firmansyah"}, small<>{"Branch Staff"})
                      )),
                      td<>{"—"},
                      td<(class_ = "num")>{"—"},
                      td<>(span<(class_ = "attendance-score")>{"99,0%"}),
                      td<>(strong<(class_ = "score-pill")>{"82"})
                  ),
                  tr<(class_    = "click role-leader-record",
                      hx_get    = "demo/employees/EMP-001",
                      hx_target = "#modal-container",
                      hx_swap   = "innerHTML")>(
                      td<>(span<(class_ = "rank-medal")>{"5"}),
                      td<>(div_<(class_ = "staff-badge-row")>(
                          span<(class_ = "avatar avatar-small avatar-rose")>{"BS"},
                          div_<>(strong<>{"Budi Santoso"}, small<>{"Branch Leader"})
                      )),
                      td<>{"18"},
                      td<(class_ = "num")>{"Rp 89.000.000"},
                      td<>(span<(class_ = "attendance-score")>{"100%"}),
                      td<>(strong<(class_ = "score-pill")>{"91"})
                  ),
                  tr<(class_    = "click management-record",
                      hx_get    = "demo/employees/EMP-100",
                      hx_target = "#modal-container",
                      hx_swap   = "innerHTML")>(
                      td<>(span<(class_ = "rank-medal")>{"6"}),
                      td<>(div_<(class_ = "staff-badge-row")>(
                          span<(class_ = "avatar avatar-small avatar-amber")>{"MP"},
                          div_<>(strong<>{"Mira Pratama"}, small<>{"Management"})
                      )),
                      td<>{"—"},
                      td<(class_ = "num")>{"—"},
                      td<>(span<(class_ = "attendance-score")>{"100%"}),
                      td<>(strong<(class_ = "score-pill")>{"92"})
                  ),
                  tr<(class_    = "click other-branch-record role-leader-record",
                      hx_get    = "demo/employees/EMP-040",
                      hx_target = "#modal-container",
                      hx_swap   = "innerHTML")>(
                      td<>(span<(class_ = "rank-medal")>{"7"}),
                      td<>(div_<(class_ = "staff-badge-row")>(
                          span<(class_ = "avatar avatar-small avatar-gold")>{"LP"},
                          div_<>(strong<>{"Lina Permata"}, small<>{"Branch Leader"})
                      )),
                      td<>{"24"},
                      td<(class_ = "num")>{"Rp 162.400.000"},
                      td<>(span<(class_ = "attendance-score")>{"96,4%"}),
                      td<>(strong<(class_ = "score-pill")>{"88"})
                  ),
                  tr<(class_    = "click other-branch-record role-leader-record",
                      hx_get    = "demo/employees/EMP-041",
                      hx_target = "#modal-container",
                      hx_swap   = "innerHTML")>(
                      td<>(span<(class_ = "rank-medal")>{"8"}),
                      td<>(div_<(class_ = "staff-badge-row")>(
                          span<(class_ = "avatar avatar-small avatar-violet")>{"DK"},
                          div_<>(strong<>{"Dedi Kurniawan"}, small<>{"Branch Leader"})
                      )),
                      td<>{"19"},
                      td<(class_ = "num")>{"Rp 128.000.000"},
                      td<>(span<(class_ = "attendance-score")>{"95,9%"}),
                      td<>(strong<(class_ = "score-pill")>{"86"})
                  ),
                  tr<(class_    = "click other-branch-record branch-team-record",
                      hx_get    = "demo/employees/EMP-046",
                      hx_target = "#modal-container",
                      hx_swap   = "innerHTML")>(
                      td<>(span<(class_ = "rank-medal")>{"9"}),
                      td<>(div_<(class_ = "staff-badge-row")>(
                          span<(class_ = "avatar avatar-small avatar-rose")>{"AH"},
                          div_<>(strong<>{"Arif Hidayat"}, small<>{"Branch Staff"})
                      )),
                      td<>{"71"},
                      td<(class_ = "num")>{"Rp 172.400.000"},
                      td<>(span<(class_ = "attendance-score")>{"97,0%"}),
                      td<>(strong<(class_ = "score-pill")>{"83"})
                  ),
                  tr<(class_    = "click other-branch-record branch-team-record",
                      hx_get    = "demo/employees/EMP-052",
                      hx_target = "#modal-container",
                      hx_swap   = "innerHTML")>(
                      td<>(span<(class_ = "rank-medal")>{"10"}),
                      td<>(div_<(class_ = "staff-badge-row")>(
                          span<(class_ = "avatar avatar-small avatar-green")>{"NP"},
                          div_<>(strong<>{"Nisa Putri"}, small<>{"Branch Staff"})
                      )),
                      td<>{"63"},
                      td<(class_ = "num")>{"Rp 151.300.000"},
                      td<>(span<(class_ = "attendance-score")>{"95,8%"}),
                      td<>(strong<(class_ = "score-pill")>{"80"})
                  )
              )
          )),
          div_<(class_ = "table-summary")>(
              "Skor dihitung dari volume, nilai transaksi, ketepatan hadir, dan umpan balik pelanggan.",
              span<(class_ = "spacer")>{},
              button<(
                  class_    = "btn ghost sm",
                  type      = "button",
                  hx_get    = "demo/performance/export",
                  hx_target = "#export-status",
                  hx_swap   = "innerHTML"
              )>{"⇩ Ekspor ringkasan"}
          ),
          div_<(id = "export-status", class_ = "sr-feedback", aria_live = "polite")>{})
    );

    return AppShell("performance", "Kinerja", "Produktivitas, target penjualan, dan kehadiran tim", content, currentRole);
}
