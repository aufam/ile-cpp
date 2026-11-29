#include <mup/html.h>

#include <algorithm>
#include <string>
#include <vector>

std::string StatusBadge(std::string label, std::string tone);

// GET demo/employees/{employeeId}
std::string EmployeeDetail(std::string employeeId, std::string currentRole) {
    using namespace mup::html;

    struct Employee {
        std::string id;
        std::string name;
        std::string role;
        std::string branchId;
        std::string branchName;
        std::string transactions;
        std::string transactionValue;
        std::string attendance;
    };
    const std::vector<Employee> employees = {
        {"EMP-018", "Rani Amelia",    "Branch Staff",  "BDG-DAGO",     "Bandung — Dago",      "84",  "Rp 242,6 jt", "97,1%"},
        {"EMP-024", "Nadia Putri",    "Branch Staff",  "BDG-DAGO",     "Bandung — Dago",      "112", "Rp 318,4 jt", "98,2%"},
        {"EMP-031", "Dimas Saputra",  "Branch Staff",  "BDG-DAGO",     "Bandung — Dago",      "98",  "Rp 286,9 jt", "95,8%"},
        {"EMP-001", "Budi Santoso",   "Branch Leader", "BDG-DAGO",     "Bandung — Dago",      "18",  "Rp 89 jt",    "100%" },
        {"EMP-040", "Lina Permata",   "Branch Leader", "BDG-BUAHBATU", "Bandung — Buah Batu", "24",  "Rp 162,4 jt", "96,4%"},
        {"EMP-041", "Dedi Kurniawan", "Branch Leader", "BDG-ANTAPANI", "Bandung — Antapani",  "19",  "Rp 128 jt",   "95,9%"},
        {"EMP-046", "Arif Hidayat",   "Branch Staff",  "BDG-BUAHBATU", "Bandung — Buah Batu", "71",  "Rp 172,4 jt", "97,0%"},
        {"EMP-052", "Nisa Putri",     "Branch Staff",  "BDG-ANTAPANI", "Bandung — Antapani",  "63",  "Rp 151,3 jt", "95,8%"},
        {"EMP-100", "Mira Pratama",   "Management",    "",             "Kantor pusat",        "—",   "—",           "100%" }
    };
    const auto found =
        std::find_if(employees.begin(), employees.end(), [&](const Employee &employee) { return employee.id == employeeId; });
    const bool visible = found != employees.end() &&
                         (currentRole == "Management" || (currentRole == "Branch Staff" && found->id == "EMP-018") ||
                          (currentRole == "Branch Leader" &&
                           (found->id == "EMP-001" || (found->role == "Branch Staff" && found->branchId == "BDG-DAGO"))));
    if (!visible) {
        return div_<(class_ = "modal-overlay")>(section<(class_ = "modal", role = "dialog")>(
            header<(class_ = "modal-head")>(h3<>{"Akses profil dibatasi"}),
            div_<(class_ = "modal-body")>(p<>{"Profil karyawan ini tidak tersedia dalam cakupan akun demo."}),
            footer<(class_ = "modal-foot")>(button<(
                                                class_    = "btn secondary",
                                                type      = "button",
                                                hx_get    = "demo/modal/closed",
                                                hx_target = "#modal-container",
                                                hx_swap   = "innerHTML"
                                            )>{"Tutup"})
        ));
    }

    const Employee   &employee     = *found;
    const bool        isManagement = currentRole == "Management";
    const std::string initials     = employee.name.substr(0, 1) + employee.name.substr(employee.name.find(' ') + 1, 1);
    std::string       managementActions;
    if (isManagement && employee.role != "Management") {
        managementActions = section<(class_ = "employee-admin-actions")>(
            h4<>{"Aksi khusus Management"},
            form<>(
                (id = "employee-transfer-form", hx_post = "demo/employees/transfer"),
                input<>((type = "hidden", name_ = "employeeId", value = employee.id)),
                label<(for_ = "transfer-branch")>{"Pindahkan karyawan ke cabang"},
                select_<(id = "transfer-branch", class_ = "select", name_ = "branchId")>(
                    option<>((value = "BDG-DAGO", selected_ = employee.branchId == "BDG-DAGO"), "Bandung — Dago"),
                    option<>((value = "BDG-BUAHBATU", selected_ = employee.branchId == "BDG-BUAHBATU"), "Bandung — Buah Batu"),
                    option<>((value = "BDG-ANTAPANI", selected_ = employee.branchId == "BDG-ANTAPANI"), "Bandung — Antapani"),
                    option<>((value = "BDG-CIMAHI", selected_ = employee.branchId == "BDG-CIMAHI"), "Cimahi")
                ),
                button<(class_ = "btn secondary sm", type = "submit")>{"Pindahkan"}
            ),
            button<>(
                (class_     = "btn danger sm",
                 type       = "button",
                 hx_delete  = "demo/employees/" + employee.id,
                 hx_target  = "#modal-container",
                 hx_swap    = "innerHTML",
                 hx_confirm = "Hapus karyawan " + employee.id + "?"),
                "Hapus karyawan"
            )
        );
    }

    return div_<(class_ = "modal-overlay")>(
        section<(class_ = "modal wide", role = "dialog", aria_labelledby = "employee-detail-title")>(
            header<(class_ = "modal-head")>(
                h3<(id = "employee-detail-title")>{"Profil karyawan"},
                button<(
                    class_     = "icon-button",
                    type       = "button",
                    aria_label = "Tutup profil",
                    hx_get     = "demo/modal/closed",
                    hx_target  = "#modal-container",
                    hx_swap    = "innerHTML"
                )>{"×"}
            ),
            div_<(class_ = "modal-body")>(
                div_<(class_ = "employee-profile-hero")>(
                    span<(class_ = "identity-avatar")>{initials},
                    div_<>(
                        span<(class_ = "eyebrow")>{employee.id + " · " + employee.branchName},
                        h2<>{employee.name},
                        p<>{employee.role}
                    ),
                    StatusBadge("Aktif", "green")
                ),
                div_<(class_ = "grid stats-3 employee-detail-stats")>(
                    div_<(class_ = "stat-card")>(
                        span<(class_ = "k")>{"Transaksi bulan ini"},
                        strong<(class_ = "v")>{employee.transactions},
                        small<>{"Ringkasan kinerja demo"}
                    ),
                    div_<(class_ = "stat-card gold")>(
                        span<(class_ = "k")>{"Nilai transaksi"},
                        strong<(class_ = "v")>{employee.transactionValue},
                        small<>{"Nilai transaksi tercatat"}
                    ),
                    div_<(class_ = "stat-card")>(
                        span<(class_ = "k")>{"Kehadiran"}, strong<(class_ = "v")>{employee.attendance}, small<>{"November 2026"}
                    )
                ),
                div_<(class_ = "grid two")>(
                    section<(class_ = "detail-card")>(
                        h4<>{"Informasi pekerjaan"},
                        div_<(class_ = "kv")>(span<(class_ = "k")>{"Peran"}, span<(class_ = "v")>{employee.role}),
                        div_<(class_ = "kv")>(span<(class_ = "k")>{"Cabang"}, span<(class_ = "v")>{employee.branchName}),
                        div_<(class_ = "kv")>(span<(class_ = "k")>{"Atasan"}, span<(class_ = "v")>{"Budi Santoso"}),
                        div_<(class_ = "kv")>(span<(class_ = "k")>{"ID karyawan"}, span<(class_ = "v")>{employee.id})
                    ),
                    section<(class_ = "detail-card")>(
                        h4<>{"Aktivitas terbaru"},
                        div_<(class_ = "history-item")>(
                            span<>{"09:32 · Mencatat transaksi pelanggan"}, StatusBadge("Transaksi", "blue")
                        ),
                        div_<(class_ = "history-item")>(span<>{"08:42 · Check-in tercatat"}, StatusBadge("Hadir", "green")),
                        div_<(class_ = "history-item")>(
                            span<>{"November · Ringkasan performa tersedia"}, StatusBadge("Kinerja", "gold")
                        )
                    )
                ),
                managementActions
            ),
            footer<(class_ = "modal-foot")>(
                button<>(
                    (class_    = "btn ghost",
                     type      = "button",
                     hx_get    = "demo/employees/" + employee.id + "/edit",
                     hx_target = "#modal-container",
                     hx_swap   = "innerHTML"),
                    "Edit profil"
                ),
                button<>(
                    (class_    = "btn primary",
                     type      = "button",
                     hx_get    = "demo/performance/" + employee.id,
                     hx_target = "#app-shell",
                     hx_swap   = "outerHTML"),
                    "Lihat kinerja"
                )
            )
        )
    );
}
