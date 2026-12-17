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

auto ile::html::Dashboard(const Employee &employee, const Branch &branch) -> std::string {
    const std::string branch_scope =
        employee.role == Role::Management || employee.role == Role::HR ? "seluruh cabang" : "cabang " + branch.name;
    const auto first_name = employee.name.substr(0, employee.name.find(' '));

    const auto content = div_<>(
        div_<(class_ = "page-title-row")>(
            div_<>(
                span<(class_ = "eyebrow")>{"RINGKASAN OPERASIONAL"},
                h2<(class_ = "page-heading")>{"Selamat datang, " + first_name},
                p<(class_ = "page-lead")>{"Pantau aktivitas " + branch_scope + " hari ini."}
            ),
            div_<(class_ = "action-row")>(
                a<(class_ = "btn primary", href = "transactions")>{"＋ Transaksi baru"},
                a<(class_ = "btn secondary", href = "queue")>{"Lihat antrian"}
            )
        ),

        div_<(class_ = "dashboard-scope-note")>(
            span<(class_ = "dashboard-scope-icon")>{"◈"},
            span<>(
                strong<>{"Ruang lingkup"},
                small<>{branch_scope + " · data untuk hari ini"}
            )
        ),

        div_<(class_ = "grid stats-4 dashboard-stats")>(
            dashboard_placeholder("total-transactions", "stat-card dashboard-placeholder"),
            dashboard_placeholder("purchase-summary", "stat-card dashboard-placeholder"),
            dashboard_placeholder("sale-summary", "stat-card dashboard-placeholder"),
            dashboard_placeholder("pending-transactions", "stat-card dashboard-placeholder")
        ),

        div_<(class_ = "grid two dashboard-main-grid")>(
            section<(class_ = "card")>(
                div_<(class_ = "card-head")>(
                    div_<>(
                        h3<>{"Aktivitas transaksi"},
                        p<(class_ = "muted")>{"Jumlah transaksi dalam tujuh hari terakhir"}
                    ),
                    span<(class_ = "spacer")>{},
                    a<(href = "transactions")>{"Semua transaksi"}
                ),
                dashboard_placeholder("transaction-activity", "card-body dashboard-activity-placeholder")
            ),
            section<(class_ = "card")>(
                div_<(class_ = "card-head")>(
                    div_<>(
                        h3<>{"Kehadiran hari ini"},
                        p<(class_ = "muted")>{"Ringkasan absensi karyawan"}
                    ),
                    span<(class_ = "spacer")>{},
                    a<(href = "attendance")>{"Lihat absensi"}
                ),
                dashboard_placeholder("attendance-summary", "card-body dashboard-activity-placeholder")
            )
        )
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

auto ile::html::TransactionActivity(const std::array<long long, 7> &counts) -> std::string {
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
        // The class is constrained to fixed CSS height steps, avoiding inline styles.
        const auto marker = "chart-bar-dynamic";
        const auto position = bars.rfind(marker);
        if (position != std::string::npos)
            bars.replace(position, std::string(marker).size(), "chart-h" + std::to_string(chart_height(counts[i], maximum)));
    }

    return hx_partial<(id = "transaction-activity", class_ = "card-body dashboard-activity-placeholder")>{
        div_<(class_ = "mini-chart-head")>(
            strong<(class_ = "chart-total num")>{std::to_string(total)},
            span<>{"transaksi dalam 7 hari"}
        ),
        div_<(class_ = "chart-bars")>{std::move(bars)}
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
