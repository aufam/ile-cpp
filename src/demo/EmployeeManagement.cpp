#include <mup/html.h>

std::string AppShell(
    std::string currentPage,
    std::string pageTitle,
    std::string subtitle,
    std::string pageContent,
    std::string currentRole = "Branch Staff"
);
std::string StatusBadge(std::string label, std::string tone);

// GET demo/employees
std::string EmployeeManagement(std::string currentRole) {
    using namespace mup::html;

    auto content = div_<>(
        div_<(class_ = "page-title-row")>(
            div_<>(
                span<(class_ = "eyebrow")>{"TIM CABANG · BANDUNG DAGO"},
                h2<(class_ = "page-heading")>{"Karyawan"},
                p<(class_ = "page-lead")>{"Kelola profil, peran, dan aktivitas tim operasional cabang."}
            ),
            button<(
                class_    = "btn primary role-management-only",
                type      = "button",
                hx_get    = "demo/employees/new",
                hx_target = "#modal-container",
                hx_swap   = "innerHTML"
            )>{"＋ Tambah karyawan"}
        ),
        div_<(class_ = "grid stats-3 compact-stats")>(
            div_<(class_ = "stat-card")>(
                span<(class_ = "k")>{"Total karyawan"}, strong<(class_ = "v")>{"12"}, small<>{"10 aktif · 1 cuti · 1 libur"}
            ),
            div_<(class_ = "stat-card gold")>(
                span<(class_ = "k")>{"Kehadiran bulan ini"}, strong<(class_ = "v")>{"96,4%"}, small<>{"Di atas target cabang 95%"}
            ),
            div_<(class_ = "stat-card")>(
                span<(class_ = "k")>{"Karyawan baru"}, strong<(class_ = "v")>{"2"}, small<>{"Bergabung dalam 90 hari"}
            )
        ),
        section<(class_ = "card employee-directory")>(
            form<>(
                (class_       = "filter-bar",
                 hx_get       = "demo/employees",
                 hx_target    = "#employee-list",
                 hx_trigger   = "input changed delay:300ms, change",
                 hx_indicator = "#employee-loading"),
                div_<(class_ = "field search-field")>(
                    label<(for_ = "employee-search")>{"Cari karyawan"},
                    input<(
                        id           = "employee-search",
                        class_       = "input",
                        type         = "search",
                        name_        = "q",
                        placeholder  = "Nama atau ID karyawan…",
                        autocomplete = "off"
                    )>
                ),
                div_<(class_ = "field")>(
                    label<(for_ = "employee-role")>{"Peran"},
                    select_<(id = "employee-role", class_ = "select", name_ = "role")>(
                        option<(value = "all")>{"Semua peran"},
                        option<(value = "Branch Staff")>{"Branch Staff"},
                        option<(value = "Branch Leader")>{"Branch Leader"},
                        option<(value = "Management")>{"Management"}
                    )
                ),
                div_<(class_ = "field")>(
                    label<(for_ = "employee-status")>{"Status"},
                    select_<(id = "employee-status", class_ = "select", name_ = "status")>(
                        option<(value = "all")>{"Semua status"},
                        option<(value = "active")>{"Aktif"},
                        option<(value = "leave")>{"Cuti"}
                    )
                ),
                div_<(class_ = "field role-management-only")>(
                    label<(for_ = "employee-branch-filter")>{"Cabang"},
                    select_<(id = "employee-branch-filter", class_ = "select")>(
                        option<(value = "all")>{"Semua cabang"},
                        option<(value = "BDG-DAGO")>{"Bandung — Dago"},
                        option<(value = "BDG-BUAHBATU")>{"Bandung — Buah Batu"},
                        option<(value = "BDG-ANTAPANI")>{"Bandung — Antapani"},
                        option<(value = "BDG-CIMAHI")>{"Cimahi"}
                    )
                ),
                button<(class_ = "btn secondary", type = "submit")>{"Terapkan"}
            ),
            div_<(id = "employee-loading", class_ = "loading-inline")>(span<(class_ = "spinner")>{}, "Memuat profil…"),
            form<>(
                (id      = "employee-registration-form",
                 class_  = "card pad employee-registration-form role-management-only",
                 hx_post = "demo/employees"),
                h3<>{"Daftarkan Branch Staff atau Branch Leader"},
                div_<(class_ = "form-grid")>(
                    div_<(class_ = "field")>(
                        label<(for_ = "new-employee-name")>{"Nama karyawan"},
                        input<(
                            id     = "new-employee-name",
                            class_ = "input",
                            name_  = "name",
                            type   = "text",
                            required,
                            placeholder = "Nama lengkap"
                        )>
                    ),
                    div_<(class_ = "field")>(
                        label<(for_ = "new-employee-role")>{"Peran"},
                        select_<(id = "new-employee-role", class_ = "select", name_ = "role")>(
                            option<(value = "Branch Staff")>{"Branch Staff"}, option<(value = "Branch Leader")>{"Branch Leader"}
                        )
                    ),
                    div_<(class_ = "field")>(
                        label<(for_ = "new-employee-branch")>{"Cabang"},
                        select_<(id = "new-employee-branch", class_ = "select", name_ = "branchId")>(
                            option<(value = "BDG-DAGO")>{"Bandung — Dago"},
                            option<(value = "BDG-BUAHBATU")>{"Bandung — Buah Batu"},
                            option<(value = "BDG-ANTAPANI")>{"Bandung — Antapani"},
                            option<(value = "BDG-CIMAHI")>{"Cimahi"}
                        )
                    ),
                    button<(class_ = "btn primary", type = "submit")>{"Daftarkan karyawan"}
                )
            ),
            div_<(id = "employee-list", class_ = "employee-grid")>(
                article<(
                    class_    = "employee-card branch-team-record",
                    hx_get    = "demo/employees/EMP-024",
                    hx_target = "#modal-container",
                    hx_swap   = "innerHTML",
                    tabindex  = "0"
                )>(mup::RuntimeAttr{"data-id=\"EMP-024\""},
                   div_<(class_ = "employee-card-top")>(
                       span<(class_ = "avatar employee-avatar")>{"NP"}, StatusBadge("Aktif", "green")
                   ),
                   h3<>{"Nadia Putri"},
                   p<(class_ = "employee-role")>{"Branch Staff"},
                   div_<(class_ = "employee-meta")>(span<>{"ID"}, strong<>{"EMP-024"}, span<>{"Bergabung"}, strong<>{"Mar 2023"}),
                   div_<(class_ = "employee-metrics")>(
                       div_<>(small<>{"TRANSAKSI"}, strong<>{"112"}), div_<>(small<>{"KEHADIRAN"}, strong<>{"98,2%"})
                   ),
                   div_<(class_ = "employee-card-foot")>(span<>{"Nilai transaksi"}, strong<>{"Rp 318,4 jt"})),
                article<(
                    class_    = "employee-card branch-team-record",
                    hx_get    = "demo/employees/EMP-031",
                    hx_target = "#modal-container",
                    hx_swap   = "innerHTML",
                    tabindex  = "0"
                )>(mup::RuntimeAttr{"data-id=\"EMP-031\""},
                   div_<(class_ = "employee-card-top")>(
                       span<(class_ = "avatar employee-avatar avatar-blue")>{"DS"}, StatusBadge("Aktif", "green")
                   ),
                   h3<>{"Dimas Saputra"},
                   p<(class_ = "employee-role")>{"Branch Staff"},
                   div_<(class_ = "employee-meta")>(span<>{"ID"}, strong<>{"EMP-031"}, span<>{"Bergabung"}, strong<>{"Jul 2022"}),
                   div_<(class_ = "employee-metrics")>(
                       div_<>(small<>{"TRANSAKSI"}, strong<>{"98"}), div_<>(small<>{"KEHADIRAN"}, strong<>{"95,8%"})
                   ),
                   div_<(class_ = "employee-card-foot")>(span<>{"Nilai transaksi"}, strong<>{"Rp 286,9 jt"})),
                article<(
                    class_    = "employee-card role-own-record",
                    hx_get    = "demo/employees/EMP-018",
                    hx_target = "#modal-container",
                    hx_swap   = "innerHTML",
                    tabindex  = "0"
                )>(mup::RuntimeAttr{"data-id=\"EMP-018\""},
                   div_<(class_ = "employee-card-top")>(
                       span<(class_ = "avatar employee-avatar avatar-violet")>{"RA"}, StatusBadge("Aktif", "green")
                   ),
                   h3<>{"Rani Amelia"},
                   p<(class_ = "employee-role")>{"Branch Staff"},
                   div_<(class_ = "employee-meta")>(span<>{"ID"}, strong<>{"EMP-018"}, span<>{"Bergabung"}, strong<>{"Jan 2024"}),
                   div_<(class_ = "employee-metrics")>(
                       div_<>(small<>{"TRANSAKSI"}, strong<>{"84"}), div_<>(small<>{"KEHADIRAN"}, strong<>{"97,1%"})
                   ),
                   div_<(class_ = "employee-card-foot")>(span<>{"Nilai transaksi"}, strong<>{"Rp 242,6 jt"})),
                article<(
                    class_    = "employee-card branch-team-record",
                    hx_get    = "demo/employees/EMP-012",
                    hx_target = "#modal-container",
                    hx_swap   = "innerHTML",
                    tabindex  = "0"
                )>(mup::RuntimeAttr{"data-id=\"EMP-012\""},
                   div_<(class_ = "employee-card-top")>(
                       span<(class_ = "avatar employee-avatar avatar-green")>{"RF"}, StatusBadge("Aktif", "green")
                   ),
                   h3<>{"Rizky Firmansyah"},
                   p<(class_ = "employee-role")>{"Branch Staff"},
                   div_<(class_ = "employee-meta")>(span<>{"ID"}, strong<>{"EMP-012"}, span<>{"Bergabung"}, strong<>{"Sep 2021"}),
                   div_<(class_ = "employee-metrics")>(
                       div_<>(small<>{"TRANSAKSI"}, strong<>{"—"}), div_<>(small<>{"KEHADIRAN"}, strong<>{"99,0%"})
                   ),
                   div_<(class_ = "employee-card-foot")>(span<>{"Status hari ini"}, strong<>{"Hadir 08:49"})),
                article<(
                    class_    = "employee-card branch-team-record",
                    hx_get    = "demo/employees/EMP-026",
                    hx_target = "#modal-container",
                    hx_swap   = "innerHTML",
                    tabindex  = "0"
                )>(mup::RuntimeAttr{"data-id=\"EMP-026\""},
                   div_<(class_ = "employee-card-top")>(
                       span<(class_ = "avatar employee-avatar avatar-rose")>{"AL"}, StatusBadge("Cuti", "blue")
                   ),
                   h3<>{"Ayu Lestari"},
                   p<(class_ = "employee-role")>{"Branch Staff"},
                   div_<(class_ = "employee-meta")>(span<>{"ID"}, strong<>{"EMP-026"}, span<>{"Bergabung"}, strong<>{"Mei 2025"}),
                   div_<(class_ = "employee-metrics")>(
                       div_<>(small<>{"TRANSAKSI"}, strong<>{"76"}), div_<>(small<>{"KEHADIRAN"}, strong<>{"94,6%"})
                   ),
                   div_<(class_ = "employee-card-foot")>(span<>{"Nilai transaksi"}, strong<>{"Rp 196,3 jt"})),
                article<(
                    class_    = "employee-card branch-team-record",
                    hx_get    = "demo/employees/EMP-038",
                    hx_target = "#modal-container",
                    hx_swap   = "innerHTML",
                    tabindex  = "0"
                )>(mup::RuntimeAttr{"data-id=\"EMP-038\""},
                   div_<(class_ = "employee-card-top")>(
                       span<(class_ = "avatar employee-avatar avatar-amber")>{"FM"}, StatusBadge("Aktif", "green")
                   ),
                   h3<>{"Fikri Ramadhan"},
                   p<(class_ = "employee-role")>{"Branch Staff"},
                   div_<(class_ = "employee-meta")>(span<>{"ID"}, strong<>{"EMP-038"}, span<>{"Bergabung"}, strong<>{"Agu 2024"}),
                   div_<(class_ = "employee-metrics")>(
                       div_<>(small<>{"TRANSAKSI"}, strong<>{"61"}), div_<>(small<>{"KEHADIRAN"}, strong<>{"96,0%"})
                   ),
                   div_<(class_ = "employee-card-foot")>(span<>{"Nilai transaksi"}, strong<>{"Rp 184,2 jt"})),
                article<(class_ = "employee-card role-leader-record role-own-record")>(
                    div_<(class_ = "employee-card-top")>(
                        span<(class_ = "avatar employee-avatar avatar-blue")>{"BS"}, StatusBadge("Branch Leader", "blue")
                    ),
                    h3<>{"Budi Santoso"},
                    p<(class_ = "employee-role")>{"Branch Leader"},
                    div_<(class_ = "employee-meta")>(span<>{"ID"}, strong<>{"EMP-001"}, span<>{"Cabang"}, strong<>{"Dago"}),
                    div_<(class_ = "employee-metrics")>(
                        div_<>(small<>{"TRANSAKSI"}, strong<>{"18"}), div_<>(small<>{"KEHADIRAN"}, strong<>{"100%"})
                    ),
                    div_<(class_ = "employee-card-foot")>(span<>{"Nilai transaksi"}, strong<>{"Rp 89 jt"})
                ),
                article<(class_ = "employee-card role-leader-record other-branch-record")>(
                    div_<(class_ = "employee-card-top")>(
                        span<(class_ = "avatar employee-avatar avatar-gold")>{"LP"}, StatusBadge("Branch Leader", "blue")
                    ),
                    h3<>{"Lina Permata"},
                    p<(class_ = "employee-role")>{"Branch Leader"},
                    div_<(class_ = "employee-meta")>(span<>{"ID"}, strong<>{"EMP-040"}, span<>{"Cabang"}, strong<>{"Buah Batu"}),
                    div_<(class_ = "employee-card-foot")>(span<>{"Kehadiran"}, strong<>{"96,4%"})
                ),
                article<(class_ = "employee-card role-management-record")>(
                    div_<(class_ = "employee-card-top")>(
                        span<(class_ = "avatar employee-avatar avatar-amber")>{"MP"}, StatusBadge("Management", "gold")
                    ),
                    h3<>{"Mira Pratama"},
                    p<(class_ = "employee-role")>{"Management"},
                    div_<(class_ = "employee-meta")>(span<>{"ID"}, strong<>{"EMP-100"}, span<>{"Akses"}, strong<>{"Perusahaan"}),
                    div_<(class_ = "employee-card-foot")>(span<>{"Kehadiran"}, strong<>{"100%"})
                ),
                article<(class_ = "employee-card role-leader-record other-branch-record")>(
                    div_<(class_ = "employee-card-top")>(
                        span<(class_ = "avatar employee-avatar avatar-violet")>{"DK"}, StatusBadge("Branch Leader", "blue")
                    ),
                    h3<>{"Dedi Kurniawan"},
                    p<(class_ = "employee-role")>{"Branch Leader"},
                    div_<(class_ = "employee-meta")>(span<>{"ID"}, strong<>{"EMP-041"}, span<>{"Cabang"}, strong<>{"Antapani"}),
                    div_<(class_ = "employee-card-foot")>(span<>{"Kehadiran"}, strong<>{"96,4%"})
                ),
                article<(class_ = "employee-card role-leader-record other-branch-record")>(
                    div_<(class_ = "employee-card-top")>(
                        span<(class_ = "avatar employee-avatar avatar-green")>{"SW"}, StatusBadge("Branch Leader", "blue")
                    ),
                    h3<>{"Sari Wulandari"},
                    p<(class_ = "employee-role")>{"Branch Leader"},
                    div_<(class_ = "employee-meta")>(span<>{"ID"}, strong<>{"EMP-042"}, span<>{"Cabang"}, strong<>{"Cimahi"}),
                    div_<(class_ = "employee-card-foot")>(span<>{"Kehadiran"}, strong<>{"95,2%"})
                ),
                article<(class_ = "employee-card branch-team-record other-branch-record")>(
                    div_<(class_ = "employee-card-top")>(
                        span<(class_ = "avatar employee-avatar avatar-rose")>{"AH"}, StatusBadge("Aktif", "green")
                    ),
                    h3<>{"Arif Hidayat"},
                    p<(class_ = "employee-role")>{"Branch Staff"},
                    div_<(class_ = "employee-meta")>(span<>{"ID"}, strong<>{"EMP-046"}, span<>{"Cabang"}, strong<>{"Buah Batu"}),
                    div_<(class_ = "employee-card-foot")>(span<>{"Kehadiran"}, strong<>{"97,0%"})
                ),
                article<(class_ = "employee-card branch-team-record other-branch-record")>(
                    div_<(class_ = "employee-card-top")>(
                        span<(class_ = "avatar employee-avatar avatar-violet")>{"NP"}, StatusBadge("Aktif", "green")
                    ),
                    h3<>{"Nisa Putri"},
                    p<(class_ = "employee-role")>{"Branch Staff"},
                    div_<(class_ = "employee-meta")>(span<>{"ID"}, strong<>{"EMP-052"}, span<>{"Cabang"}, strong<>{"Antapani"}),
                    div_<(class_ = "employee-card-foot")>(span<>{"Kehadiran"}, strong<>{"95,8%"})
                )
            ),
            div_<(class_ = "table-summary")>(
                "Menampilkan 6 dari 12 karyawan cabang",
                span<(class_ = "spacer")>{},
                button<(
                    class_    = "btn ghost sm",
                    type      = "button",
                    hx_get    = "demo/employees?page=2",
                    hx_target = "#employee-list",
                    hx_swap   = "innerHTML"
                )>{"Muat karyawan lainnya →"}
            )
        ),
        div_<>(
            (class_ = "employee-empty-state", hidden),
            div_<(class_ = "empty")>(
                div_<(class_ = "icon")>{"♙"}, h4<>{"Karyawan tidak ditemukan"}, p<>{"Coba kata kunci atau filter yang berbeda."}
            )
        )
    );

    return AppShell("employees", "Karyawan", "Profil dan aktivitas tim operasional", content, currentRole);
}
