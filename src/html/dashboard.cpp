module;

#include <algorithm>
#include <array>
#include <string>
#include <utility>

#include <mup/html.h>

module ile;
using namespace mup::html;

static auto format_idr(long long amount) -> std::string {
    const auto digits = std::to_string(amount);
    std::string formatted = "Rp ";
    for (std::size_t i = 0; i < digits.size(); ++i) {
        if (i > 0 && (digits.size() - i) % 3 == 0)
            formatted += '.';
        formatted += digits[i];
    }
    return formatted;
}

static auto chart_height(long long count, long long maximum) -> int {
    if (count <= 0 || maximum <= 0)
        return 0;

    const auto percent = static_cast<int>(static_cast<double>(count) * 100.0 / static_cast<double>(maximum));
    return std::min(100, std::max(10, ((percent + 9) / 10) * 10));
}

auto ile::html::stat_card_content(std::string label, std::string value, std::string detail, std::string icon)
    -> std::string {
    return div_<>(
        div_<(class_ = "stat-topline")>(
            span<(class_ = "k")>{std::move(label)},
            span<(class_ = "stat-icon")>{std::move(icon)}
        ),
        strong<(class_ = "v num")>{std::move(value)},
        span<(class_ = "trend")>{std::move(detail)}
    );
}

auto ile::html::dashboard_placeholder(std::string element_id, std::string class_name) -> std::string {
    return div_<>(
        (id = std::move(element_id), class_ = std::move(class_name))
    );
}

auto ile::html::dashboard_panel(
    std::string title, std::string subtitle, std::string link_text, std::string route, std::string partial_id
) -> std::string {
    return section<(class_ = "card")>(
        div_<(class_ = "card-head")>(
            div_<>(
                h3<>{std::move(title)},
                p<(class_ = "muted")>{std::move(subtitle)}
            ),
            span<(class_ = "spacer")>{},
            a<>((href = route), std::move(link_text))
        ),
        dashboard_placeholder(std::move(partial_id), "card-body dashboard-activity-placeholder")
    );
}

auto ile::html::activity_chart_content(std::string summary, const std::array<long long, 7> &counts) -> std::string {
    static constexpr std::array<const char *, 7> labels{"H-6", "H-5", "H-4", "H-3", "H-2", "Kemarin", "Hari ini"};
    const auto maximum = *std::max_element(counts.begin(), counts.end());
    long long total = 0;
    for (const auto count : counts)
        total += count;

    std::string bars;
    for (std::size_t i = 0; i < counts.size(); ++i) {
        bars += div_<(class_ = "chart-col")>(
            span<(class_ = "chart-item-count")>{std::to_string(counts[i])},
            span<(class_ = "chart-bar chart-bar-dynamic")>{},
            small<(class_ = "chart-item-label")>{labels[i]}
        );
        const auto marker = "chart-bar-dynamic";
        const auto position = bars.rfind(marker);
        if (position != std::string::npos)
            bars.replace(position, std::string(marker).size(), "chart-h" + std::to_string(chart_height(counts[i], maximum)));
    }

    return div_<>(
        div_<(class_ = "mini-chart-head")>(
            strong<(class_ = "chart-total num")>{std::to_string(total)},
            span<>{std::move(summary)}
        ),
        div_<(class_ = "chart-bars")>{std::move(bars)}
    );
}

auto ile::html::Dashboard(const Employee &employee, const Branch &branch) -> std::string {
    const bool is_management = employee.role == Role::Management;
    const bool is_hr = employee.role == Role::HR;
    const std::string branch_scope = is_management || is_hr ? "seluruh cabang" : "cabang " + branch.name;
    const auto first_name = employee.name.substr(0, employee.name.find(' '));

    std::string heading = "Ringkasan Operasional";
    std::string lead;
    std::string scope = branch_scope + " · data untuk hari ini";
    std::string actions;
    std::string metrics;
    std::string panels;

    if (is_management) {
        heading = "Ikhtisar Perusahaan";
        lead = "Pantau performa operasional dari seluruh cabang.";
        scope = "Seluruh cabang · konsolidasi operasional hari ini";
        actions = div_<(class_ = "action-row")>(
            a<(class_ = "btn primary", href = "branches")>{"Lihat cabang"},
            a<(class_ = "btn secondary", href = "transactions")>{"Semua transaksi"}
        );
        metrics = div_<(class_ = "grid stats-4 dashboard-stats")>(
            dashboard_placeholder("total-transactions", "stat-card dashboard-placeholder"),
            dashboard_placeholder("active-branches", "stat-card dashboard-placeholder"),
            dashboard_placeholder("purchase-summary", "stat-card dashboard-placeholder"),
            dashboard_placeholder("sale-summary", "stat-card dashboard-placeholder"),
            dashboard_placeholder("pending-transactions", "stat-card dashboard-placeholder")
        );
        panels = div_<(class_ = "grid two dashboard-main-grid")>(
            dashboard_panel(
                "Aktivitas seluruh cabang", "Jumlah transaksi dalam tujuh hari terakhir", "Semua transaksi",
                "transactions", "transaction-activity"
            ),
            dashboard_panel(
                "Kehadiran lintas cabang", "Ringkasan absensi hari ini", "Lihat absensi", "attendance",
                "attendance-summary"
            )
        );
    } else if (is_hr) {
        heading = "Ringkasan SDM";
        lead = "Pantau kondisi karyawan dan kehadiran di seluruh cabang.";
        scope = "Seluruh cabang · fokus pada kehadiran dan karyawan";
        actions = div_<(class_ = "action-row")>(
            a<(class_ = "btn primary", href = "attendance")>{"Tinjau absensi"},
            a<(class_ = "btn secondary", href = "employees")>{"Direktori karyawan"}
        );
        metrics = div_<(class_ = "grid stats-4 dashboard-stats")>(
            dashboard_placeholder("total-employees", "stat-card dashboard-placeholder"),
            dashboard_placeholder("present-employees", "stat-card dashboard-placeholder"),
            dashboard_placeholder("late-checkins", "stat-card dashboard-placeholder gold"),
            dashboard_placeholder("missing-checkins", "stat-card dashboard-placeholder")
        );
        panels = div_<(class_ = "grid two dashboard-main-grid")>(
            dashboard_panel(
                "Tren kehadiran", "Jumlah check-in dalam tujuh hari terakhir", "Kalender absensi", "calendar",
                "attendance-activity"
            ),
            dashboard_panel(
                "Kehadiran hari ini", "Ringkasan kehadiran karyawan", "Lihat absensi", "attendance",
                "attendance-summary"
            )
        );
    } else {
        lead = "Pantau aktivitas cabang " + branch.name + " hari ini.";
        actions = div_<(class_ = "action-row")>(
            a<(class_ = "btn primary", href = "transactions")>{"＋ Transaksi baru"},
            a<(class_ = "btn secondary", href = "queue")>{"Lihat antrian"}
        );
        metrics = div_<(class_ = "grid stats-4 dashboard-stats")>(
            dashboard_placeholder("total-transactions", "stat-card dashboard-placeholder"),
            dashboard_placeholder("purchase-summary", "stat-card dashboard-placeholder"),
            dashboard_placeholder("sale-summary", "stat-card dashboard-placeholder"),
            dashboard_placeholder("pending-transactions", "stat-card dashboard-placeholder")
        );
        panels = div_<(class_ = "grid two dashboard-main-grid")>(
            dashboard_panel(
                "Aktivitas transaksi", "Jumlah transaksi dalam tujuh hari terakhir", "Semua transaksi",
                "transactions", "transaction-activity"
            ),
            dashboard_panel(
                "Kehadiran hari ini", "Ringkasan absensi karyawan", "Lihat absensi", "attendance",
                "attendance-summary"
            )
        );
    }

    const auto content = div_<>(
        div_<(class_ = "page-title-row")>(
            div_<>(
                span<(class_ = "eyebrow")>{is_hr ? "SDM & KEHADIRAN" : is_management ? "OPERASIONAL PERUSAHAAN" : "RINGKASAN OPERASIONAL"},
                h2<(class_ = "page-heading")>{heading},
                p<(class_ = "page-lead")>{
                    (is_management || is_hr ? lead : "Selamat datang, " + first_name + " — " + lead)
                }
            ),
            std::move(actions)
        ),

        div_<(class_ = "dashboard-scope-note")>(
            span<(class_ = "dashboard-scope-icon")>{"◈"},
            span<>(
                strong<>{"Ruang lingkup"},
                small<>{scope}
            )
        ),

        std::move(metrics),
        std::move(panels)
    );

    return App(Page::Dashboard, employee, branch, content);
}

auto ile::html::TotalTransactions(long long count) -> std::string {
    return hx_partial<(id = "total-transactions", class_ = "stat-card dashboard-placeholder")>{
        stat_card_content("Transaksi hari ini", std::to_string(count), "seluruh jenis transaksi", "◆")
    };
}

auto ile::html::PurchaseSummary(long long count, long long amount) -> std::string {
    return hx_partial<(id = "purchase-summary", class_ = "stat-card dashboard-placeholder gold")>{
        stat_card_content("Pembelian hari ini", format_idr(amount), std::to_string(count) + " transaksi", "↓")
    };
}

auto ile::html::SaleSummary(long long count, long long amount) -> std::string {
    return hx_partial<(id = "sale-summary", class_ = "stat-card dashboard-placeholder")>{
        stat_card_content("Penjualan hari ini", format_idr(amount), std::to_string(count) + " transaksi", "↑")
    };
}

auto ile::html::PendingTransactions(long long count) -> std::string {
    return hx_partial<(id = "pending-transactions", class_ = "stat-card dashboard-placeholder")>{
        stat_card_content("Menunggu diproses", std::to_string(count), "transaksi berstatus menunggu", "◷")
    };
}

auto ile::html::ActiveBranches(long long active, long long total) -> std::string {
    return hx_partial<(id = "active-branches", class_ = "stat-card dashboard-placeholder")>{
        stat_card_content("Cabang aktif", std::to_string(active), "dari " + std::to_string(total) + " cabang", "⌂")
    };
}

auto ile::html::TransactionActivity(const std::array<long long, 7> &counts) -> std::string {
    return hx_partial<(id = "transaction-activity", class_ = "card-body dashboard-activity-placeholder")>{
        activity_chart_content("transaksi dalam 7 hari", counts)
    };
}

auto ile::html::AttendanceActivity(const std::array<long long, 7> &counts) -> std::string {
    return hx_partial<(id = "attendance-activity", class_ = "card-body dashboard-activity-placeholder")>{
        activity_chart_content("check-in dalam 7 hari", counts)
    };
}

auto ile::html::AttendanceSummary(long long present, long long scheduled, long long late) -> std::string {
    const auto not_checked_in = std::max(0LL, scheduled - present);

    return hx_partial<(id = "attendance-summary", class_ = "card-body dashboard-activity-placeholder")>{
        div_<(class_ = "attendance-summary-stats")>(
            div_<>(
                strong<(class_ = "attendance-present")>{std::to_string(present)},
                small<>{"Hadir"}
            ),
            div_<>(
                strong<(class_ = "attendance-late")>{std::to_string(late)},
                small<>{"Terlambat"}
            ),
            div_<>(
                strong<>{std::to_string(not_checked_in)},
                small<>{"Belum hadir"}
            )
        ),
        p<(class_ = "attendance-summary-note")>{
            std::to_string(present) + " dari " + std::to_string(scheduled) + " karyawan terjadwal sudah hadir."
        }
    };
}

auto ile::html::TotalEmployees(long long count) -> std::string {
    return hx_partial<(id = "total-employees", class_ = "stat-card dashboard-placeholder")>{
        stat_card_content("Total karyawan", std::to_string(count), "di seluruh organisasi", "♙")
    };
}

auto ile::html::PresentEmployees(long long present, long long scheduled) -> std::string {
    return hx_partial<(id = "present-employees", class_ = "stat-card dashboard-placeholder")>{
        stat_card_content(
            "Hadir hari ini", std::to_string(present) + " / " + std::to_string(scheduled), "karyawan terjadwal", "✓"
        )
    };
}

auto ile::html::LateCheckIns(long long count) -> std::string {
    return hx_partial<(id = "late-checkins", class_ = "stat-card dashboard-placeholder gold")>{
        stat_card_content("Terlambat hari ini", std::to_string(count), "check-in melewati jadwal", "◷")
    };
}

auto ile::html::MissingCheckIns(long long count) -> std::string {
    return hx_partial<(id = "missing-checkins", class_ = "stat-card dashboard-placeholder")>{
        stat_card_content("Belum check-in", std::to_string(count), "karyawan terjadwal", "!")
    };
}
