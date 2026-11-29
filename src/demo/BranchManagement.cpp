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

// GET demo/branches
std::string BranchManagement(std::string currentRole) {
    using namespace mup::html;

    auto content = div_<(class_ = "branch-management-view")>(
        div_<(class_ = "page-title-row")>(
            div_<>(
                span<(class_ = "eyebrow")>{"JARINGAN ILE"},
                h2<(class_ = "page-heading")>{"Cabang"},
                p<(class_ = "page-lead")>{
                    currentRole == "Management" ? "Pantau operasional seluruh cabang ILE."
                                                : "Pantau aktivitas cabang Bandung — Dago."
                }
            ),
            button<(
                class_    = "btn primary role-management-only",
                type      = "button",
                hx_get    = "demo/branches/new",
                hx_target = "#modal-container",
                hx_swap   = "innerHTML"
            )>{"＋ Tambah cabang"}
        ),
        div_<(class_ = "grid stats-4")>(
            div_<(class_ = "stat-card")>(
                span<(class_ = "k")>{"Cabang aktif"},
                strong<(class_ = "v")>{currentRole == "Management" ? "08" : "01"},
                small<>{currentRole == "Management" ? "Bandung Raya dan sekitarnya" : "Cabang penugasan"}
            ),
            div_<(class_ = "stat-card gold")>(
                span<(class_ = "k")>{"Transaksi hari ini"},
                strong<(class_ = "v")>{currentRole == "Management" ? "186" : "28"},
                small<>{currentRole == "Management" ? "Di seluruh jaringan ILE" : "Cabang Bandung — Dago"}
            ),
            div_<(class_ = "stat-card")>(
                span<(class_ = "k")>{"Nilai penjualan"},
                strong<(class_ = "v")>{currentRole == "Management" ? "Rp 1,42 M" : "Rp 184 jt"},
                small<>{"Akumulasi hari ini"}
            ),
            div_<(class_ = "stat-card")>(
                span<(class_ = "k")>{"Kehadiran"},
                strong<(class_ = "v")>{currentRole == "Management" ? "94,8%" : "92%"},
                small<>{currentRole == "Management" ? "Perusahaan" : "Cabang Dago"}
            )
        ),
        div_<(class_ = "branch-map-summary role-management-only")>(
            div_<(class_ = "branch-map-copy")>(
                span<(class_ = "eyebrow")>{"ILE NETWORK"},
                h3<>{"Jaringan cabang Bandung"},
                p<>{"Pratinjau mock untuk 8 lokasi cabang di jaringan ILE."}
            ),
            div_<(class_ = "branch-mini-map")>(
                span<(class_ = "map-road road-one")>{},
                span<(class_ = "map-road road-two")>{},
                span<(class_ = "map-road road-three")>{},
                span<(class_ = "branch-map-pin map-pin-one")>{"●"},
                span<(class_ = "branch-map-pin map-pin-two")>{"●"},
                span<(class_ = "branch-map-pin map-pin-three")>{"●"},
                span<(class_ = "branch-map-pin map-pin-four")>{"●"},
                span<(class_ = "branch-map-label label-dago")>{"DAGO"},
                span<(class_ = "branch-map-label label-buahbatu")>{"BUAH BATU"},
                span<(class_ = "branch-map-label label-antapani")>{"ANTAPANI"}
            ),
            div_<(class_ = "branch-network-legend")>(
                span<>(i<(class_ = "legend-dot green-dot")>{}, "Online"),
                span<>(i<(class_ = "legend-dot amber-dot")>{}, "Perlu perhatian"),
                small<>{"Pembaruan 09:41 WIB"}
            )
        ),
        div_<(class_ = "branch-toolbar")>(
            div_<>(h3<>{"Ringkasan cabang"}, p<(class_ = "muted")>{"Aktivitas dan performa hari ini"}),
            span<(class_ = "spacer")>{},
            form<>(
                (hx_get     = "demo/branches",
                 hx_target  = "#app-shell",
                 hx_trigger = "change",
                 hx_swap    = "outerHTML",
                 class_     = "branch-filter role-management-only"),
                select_<(class_ = "select", name_ = "region", aria_label = "Pilih wilayah")>(
                    option<(value = "all")>{"Semua wilayah"}, option<(value = "bandung")>{"Bandung"}
                )
            )
        ),
        div_<(id = "branch-cards", class_ = "grid three branch-grid")>(
            article<
                (class_    = "card pad branch-card own-branch",
                 hx_get    = "demo/branches/BDG-DAGO",
                 hx_target = "#branch-detail",
                 hx_swap   = "innerHTML",
                 tabindex  = "0")
            >(div_<(class_ = "branch-card-top")>(
                  div_<(class_ = "branch-card-icon")>{"DG"},
                  div_<>(h3<>{"Bandung — Dago"}, small<>{"Jl. Ir. H. Juanda No. 88"}),
                  StatusBadge("Aktif", "green")
              ),
              div_<(class_ = "branch-card-meta")>(
                  span<>{"Branch Leader"}, strong<>{"Budi Santoso"}, span<>{"Buka"}, strong<>{"08.30 – 20.00"}
              ),
              div_<(class_ = "branch-stats")>(
                  div_<>(strong<>{"28"}, span<>{"Transaksi"}),
                  div_<>(strong<>{"Rp 184 jt"}, span<>{"Nilai"}),
                  div_<>(strong<>{"11/12"}, span<>{"Hadir"}),
                  div_<>(strong<>{"92"}, span<>{"Skor"})
              ),
              div_<(class_ = "branch-card-foot")>(
                  span<(class_ = "live-pulse")>{},
                  "Demo · 3 perangkat",
                  span<(class_ = "spacer")>{},
                  a<(href      = "demo/transactions/new",
                     hx_get    = "demo/transactions/new",
                     hx_target = "#app-shell",
                     hx_swap   = "outerHTML")>{"Transaksi baru →"}
              )),
            article<
                (class_    = "card pad branch-card other-branch-record",
                 hx_get    = "demo/branches/BDG-BUAHBATU",
                 hx_target = "#branch-detail",
                 hx_swap   = "innerHTML",
                 tabindex  = "0")
            >(div_<(class_ = "branch-card-top")>(
                  div_<(class_ = "branch-card-icon gold-branch-icon")>{"BB"},
                  div_<>(h3<>{"Bandung — Buah Batu"}, small<>{"Jl. Buah Batu No. 154"}),
                  StatusBadge("Aktif", "green")
              ),
              div_<(class_ = "branch-card-meta")>(
                  span<>{"Branch Leader"}, strong<>{"Lina Permata"}, span<>{"Buka"}, strong<>{"08.30 – 20.00"}
              ),
              div_<(class_ = "branch-stats")>(
                  div_<>(strong<>{"24"}, span<>{"Transaksi"}),
                  div_<>(strong<>{"Rp 162 jt"}, span<>{"Nilai"}),
                  div_<>(strong<>{"14/15"}, span<>{"Hadir"}),
                  div_<>(strong<>{"89"}, span<>{"Skor"})
              ),
              div_<(class_ = "branch-card-foot")>(
                  span<(class_ = "live-pulse")>{},
                  "Demo · 2 perangkat",
                  span<(class_ = "spacer")>{},
                  a<(href      = "demo/branches/BDG-BUAHBATU",
                     hx_get    = "demo/branches/BDG-BUAHBATU",
                     hx_target = "#branch-detail",
                     hx_swap   = "innerHTML")>{"Detail →"}
              )),
            article<
                (class_    = "card pad branch-card other-branch-record",
                 hx_get    = "demo/branches/BDG-ANTAPANI",
                 hx_target = "#branch-detail",
                 hx_swap   = "innerHTML",
                 tabindex  = "0")
            >(div_<(class_ = "branch-card-top")>(
                  div_<(class_ = "branch-card-icon violet-branch-icon")>{"AT"},
                  div_<>(h3<>{"Bandung — Antapani"}, small<>{"Jl. Terusan Jakarta No. 72"}),
                  StatusBadge("Aktif", "green")
              ),
              div_<(class_ = "branch-card-meta")>(
                  span<>{"Branch Leader"}, strong<>{"Dedi Kurniawan"}, span<>{"Buka"}, strong<>{"09.00 – 20.00"}
              ),
              div_<(class_ = "branch-stats")>(
                  div_<>(strong<>{"19"}, span<>{"Transaksi"}),
                  div_<>(strong<>{"Rp 128 jt"}, span<>{"Nilai"}),
                  div_<>(strong<>{"10/11"}, span<>{"Hadir"}),
                  div_<>(strong<>{"86"}, span<>{"Skor"})
              ),
              div_<(class_ = "branch-card-foot")>(
                  span<(class_ = "live-pulse")>{},
                  "Demo · 2 perangkat",
                  span<(class_ = "spacer")>{},
                  a<(href      = "demo/branches/BDG-ANTAPANI",
                     hx_get    = "demo/branches/BDG-ANTAPANI",
                     hx_target = "#branch-detail",
                     hx_swap   = "innerHTML")>{"Detail →"}
              )),
            article<
                (class_    = "card pad branch-card other-branch-record",
                 hx_get    = "demo/branches/BDG-CIMAHI",
                 hx_target = "#branch-detail",
                 hx_swap   = "innerHTML",
                 tabindex  = "0")
            >(div_<(class_ = "branch-card-top")>(
                  div_<(class_ = "branch-card-icon green-branch-icon")>{"CM"},
                  div_<>(h3<>{"Cimahi"}, small<>{"Jl. Gandawijaya No. 28"}),
                  StatusBadge("Perhatian", "amber")
              ),
              div_<(class_ = "branch-card-meta")>(
                  span<>{"Branch Leader"}, strong<>{"Sari Wulandari"}, span<>{"Buka"}, strong<>{"08.30 – 20.00"}
              ),
              div_<(class_ = "branch-stats")>(
                  div_<>(strong<>{"17"}, span<>{"Transaksi"}),
                  div_<>(strong<>{"Rp 94 jt"}, span<>{"Nilai"}),
                  div_<>(strong<>{"9/12"}, span<>{"Hadir"}),
                  div_<>(strong<>{"78"}, span<>{"Skor"})
              ),
              div_<(class_ = "branch-card-foot warning-foot")>(
                  span<(class_ = "live-pulse warning-pulse")>{},
                  "3 karyawan belum check-in",
                  span<(class_ = "spacer")>{},
                  a<(href      = "demo/branches/BDG-CIMAHI",
                     hx_get    = "demo/branches/BDG-CIMAHI",
                     hx_target = "#branch-detail",
                     hx_swap   = "innerHTML")>{"Tinjau →"}
              )),
            article<
                (class_    = "card pad branch-card other-branch-record",
                 hx_get    = "demo/branches/BDG-SETIABUDI",
                 hx_target = "#branch-detail",
                 hx_swap   = "innerHTML",
                 tabindex  = "0")
            >(div_<(class_ = "branch-card-top")>(
                  div_<(class_ = "branch-card-icon")>{"SB"},
                  div_<>(h3<>{"Bandung — Setiabudi"}, small<>{"Jl. Dr. Setiabudi No. 208"}),
                  StatusBadge("Aktif", "green")
              ),
              div_<(class_ = "branch-card-meta")>(
                  span<>{"Branch Leader"}, strong<>{"Andi Firmansyah"}, span<>{"Buka"}, strong<>{"08.30 – 20.00"}
              ),
              div_<(class_ = "branch-stats")>(
                  div_<>(strong<>{"21"}, span<>{"Transaksi"}),
                  div_<>(strong<>{"Rp 149 jt"}, span<>{"Nilai"}),
                  div_<>(strong<>{"13/13"}, span<>{"Hadir"}),
                  div_<>(strong<>{"91"}, span<>{"Skor"})
              ),
              div_<(class_ = "branch-card-foot")>(
                  span<(class_ = "live-pulse")>{},
                  "Demo · 4 perangkat",
                  span<(class_ = "spacer")>{},
                  a<(href      = "demo/branches/BDG-SETIABUDI",
                     hx_get    = "demo/branches/BDG-SETIABUDI",
                     hx_target = "#branch-detail",
                     hx_swap   = "innerHTML")>{"Detail →"}
              )),
            article<
                (class_    = "card pad branch-card other-branch-record",
                 hx_get    = "demo/branches/BDG-KOTA",
                 hx_target = "#branch-detail",
                 hx_swap   = "innerHTML",
                 tabindex  = "0")
            >(div_<(class_ = "branch-card-top")>(
                  div_<(class_ = "branch-card-icon gold-branch-icon")>{"KT"},
                  div_<>(h3<>{"Bandung — Kota"}, small<>{"Jl. Asia Afrika No. 116"}),
                  StatusBadge("Aktif", "green")
              ),
              div_<(class_ = "branch-card-meta")>(
                  span<>{"Branch Leader"}, strong<>{"Maya Puspita"}, span<>{"Buka"}, strong<>{"09.00 – 20.00"}
              ),
              div_<(class_ = "branch-stats")>(
                  div_<>(strong<>{"16"}, span<>{"Transaksi"}),
                  div_<>(strong<>{"Rp 112 jt"}, span<>{"Nilai"}),
                  div_<>(strong<>{"12/13"}, span<>{"Hadir"}),
                  div_<>(strong<>{"85"}, span<>{"Skor"})
              ),
              div_<(class_ = "branch-card-foot")>(
                  span<(class_ = "live-pulse")>{},
                  "Demo · 2 perangkat",
                  span<(class_ = "spacer")>{},
                  a<(href      = "demo/branches/BDG-KOTA",
                     hx_get    = "demo/branches/BDG-KOTA",
                     hx_target = "#branch-detail",
                     hx_swap   = "innerHTML")>{"Detail →"}
              ))
        ),
        section<(id = "branch-detail", class_ = "card branch-detail-preview")>(
            header<(class_ = "card-head")>(
                div_<>(
                    h3<>{"Aktivitas Cabang Dago"}, p<(class_ = "muted")>{"Ringkasan aktivitas yang tersinkron dengan jaringan"}
                ),
                span<(class_ = "spacer")>{},
                StatusBadge("Pratinjau", "green")
            ),
            div_<(class_ = "card-body")>(div_<(class_ = "hub-columns")>(
                div_<(class_ = "history-list")>(
                    div_<(class_ = "history-item")>(
                        span<>{"09:41 · TRX-2026-0842 menunggu verifikasi"}, StatusBadge("Transaksi", "amber")
                    ),
                    div_<(class_ = "history-item")>(
                        span<>{"09:32 · Nadia Putri mencatat buyback 18K"}, StatusBadge("Transaksi", "blue")
                    ),
                    div_<(class_ = "history-item")>(
                        span<>{"09:08 · Dimas Saputra check-in terlambat"}, StatusBadge("Absensi", "amber")
                    )
                ),
                div_<(class_ = "branch-performance-box")>(
                    div_<>(span<(class_ = "k")>{"Target harian"}, strong<>{"74% tercapai"}),
                    div_<(class_ = "bar-top")>(
                        span<(class_ = "track")>(span<(class_ = "fill gold w74")>{}), span<(class_ = "num")>{"74%"}
                    ),
                    a<(class_    = "btn secondary block",
                       href      = "demo/branches/BDG-DAGO",
                       hx_get    = "demo/branches/BDG-DAGO",
                       hx_target = "#branch-detail",
                       hx_swap   = "innerHTML")>{"Buka ringkasan cabang"}
                )
            ))
        )
    );

    return AppShell("branches", "Cabang", "Ringkasan kinerja cabang ILE", content, currentRole);
}
