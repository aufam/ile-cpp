module;

#include <mup/html.h>

#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <string>
#include <vector>

module ile.templates;

// GET dashboard
std::string templates::Dashboard(const Employee &e, const Branch &b, const Stats &s) {
    using namespace mup::html;

    const auto can_view_employee = [&](const Employee &employee) {
        if (e.role == Role::Management)
            return true;
        if (employee.id == e.id)
            return true;
        return e.role == Role::BranchLeader && employee.role == Role::BranchStaff && employee.branch_id == e.branch_id;
    };

    const auto can_view_transaction = [&](const Transaction &transaction) {
        if (e.role == Role::Management)
            return true;
        return e.branch_id && transaction.branch_id == *e.branch_id;
    };

    const auto employee_for = [&](long long employee_id) -> const Employee * {
        if (e.id == employee_id)
            return &e;
        const auto found = std::find_if(s.employees.begin(), s.employees.end(), [&](const Employee &employee) {
            return employee.id == employee_id;
        });
        return found == s.employees.end() ? nullptr : &*found;
    };

    const auto format_rupiah = [](long long amount) {
        std::string digits = std::to_string(std::max(0LL, amount));
        for (std::ptrdiff_t position = static_cast<std::ptrdiff_t>(digits.size()) - 3; position > 0; position -= 3)
            digits.insert(static_cast<std::size_t>(position), ".");
        return "Rp " + digits;
    };

    const auto format_weight = [](long long weight_mg) {
        const long long grams     = weight_mg / 1000;
        const long long remainder = weight_mg % 1000;
        if (remainder == 0)
            return std::to_string(grams) + " g";

        std::string fraction = std::to_string(remainder + 1000).substr(1);
        while (!fraction.empty() && fraction.back() == '0')
            fraction.pop_back();
        return std::to_string(grams) + "," + fraction + " g";
    };

    const auto transaction_type_name = [](TransactionType type) {
        return type == TransactionType::Purchase ? "Beli emas" : "Jual emas";
    };

    const auto transaction_status = [](TransactionStatus status) -> std::pair<std::string, std::string> {
        switch (status) {
        case TransactionStatus::Draft: return {"Draft", "gray"};
        case TransactionStatus::Pending: return {"Menunggu", "amber"};
        case TransactionStatus::Completed: return {"Selesai", "green"};
        case TransactionStatus::Cancelled: return {"Dibatalkan", "red"};
        }
        return {"Tidak diketahui", "gray"};
    };

    const auto                             today = std::chrono::floor<std::chrono::days>(std::chrono::system_clock::now());
    const std::chrono::year_month_day      date{today};
    constexpr std::array<const char *, 7>  weekdays{"MINGGU", "SENIN", "SELASA", "RABU", "KAMIS", "JUMAT", "SABTU"};
    constexpr std::array<const char *, 12> months{
        "JANUARI", "FEBRUARI", "MARET", "APRIL", "MEI", "JUNI", "JULI", "AGUSTUS", "SEPTEMBER", "OKTOBER", "NOVEMBER", "DESEMBER"
    };
    const auto        weekday_index = std::chrono::weekday{today}.c_encoding();
    const auto        month_index   = static_cast<unsigned>(date.month()) - 1;
    const std::string date_label    = std::string(weekdays[weekday_index]) + ", " +
                                      std::to_string(static_cast<unsigned>(date.day())) + " " + months[month_index] + " " +
                                      std::to_string(static_cast<int>(date.year()));

    std::vector<const Transaction *> visible_transactions;
    for (const auto &transaction : s.transactions)
        if (can_view_transaction(transaction))
            visible_transactions.push_back(&transaction);

    struct ItemActivity {
        std::string name;
        std::string variant;
        std::size_t transaction_count;
        long long   value_idr;
        long long   last_transaction_id;
    };
    std::vector<ItemActivity> item_activity;
    for (const auto *transaction : visible_transactions) {
        for (const auto &item : transaction->items) {
            const auto existing = std::find_if(item_activity.begin(), item_activity.end(), [&](const ItemActivity &entry) {
                return entry.name == item.name && entry.variant == item.variant;
            });
            if (existing == item_activity.end()) {
                item_activity.push_back({item.name, item.variant, 1, item.subtotal, transaction->id});
            } else {
                if (existing->last_transaction_id != transaction->id) {
                    ++existing->transaction_count;
                    existing->last_transaction_id = transaction->id;
                }
                existing->value_idr += item.subtotal;
            }
        }
    }

    std::sort(item_activity.begin(), item_activity.end(), [](const ItemActivity &left, const ItemActivity &right) {
        if (left.transaction_count != right.transaction_count)
            return left.transaction_count > right.transaction_count;
        return left.value_idr > right.value_idr;
    });
    const std::size_t highest_item_count = item_activity.empty() ? 0 : item_activity.front().transaction_count;
    std::string       chart_bars;
    const auto        chart_item_count = std::min<std::size_t>(8, item_activity.size());
    for (std::size_t index = 0; index < chart_item_count; ++index) {
        const auto &item  = item_activity[index];
        int         level = highest_item_count == 0 ? 0 : static_cast<int>((item.transaction_count * 100) / highest_item_count);
        if (item.transaction_count > 0)
            level = std::max(10, level);
        level                        = std::min(100, ((level + 5) / 10) * 10);
        const std::string bar_class  = std::string("chart-bar chart-h") + std::to_string(level) + (index == 0 ? " gold-bar" : "");
        const std::string item_label = item.name + (item.variant.empty() ? "" : " · " + item.variant);
        const std::string short_name = item_label.size() > 12 ? item_label.substr(0, 11) + "…" : item_label;
        chart_bars += div_<(class_ = "chart-col item-chart-col")>(
            strong<(class_ = "chart-item-count")>{std::to_string(item.transaction_count)},
            span<>((class_ = bar_class), ""),
            small<(class_ = "chart-item-label")>{short_name}
        );
    }
    if (chart_bars.empty())
        chart_bars = div_<(class_ = "chart-empty")>{"Belum ada item transaksi dalam cakupan ini."};

    std::string transaction_rows;
    const auto  row_count = std::min<std::size_t>(4, visible_transactions.size());
    for (std::size_t index = 0; index < row_count; ++index) {
        const auto       &transaction = *visible_transactions[index];
        const auto        status      = transaction_status(transaction.status);
        const std::string transaction_path =
            "transactions/" +
            (transaction.transaction_number.empty() ? std::to_string(transaction.id) : transaction.transaction_number);
        const std::string item_name = transaction.items.empty() ? "Item emas" : transaction.items.front().name;
        const std::string weight    = transaction.items.empty() ? "—" : format_weight(transaction.items.front().weight_mg);

        transaction_rows += tr<>(
            (class_ = "click", hx_get = transaction_path, hx_target = "#modal-container", hx_swap = "innerHTML"),
            td<>(strong<>{transaction.transaction_number}, small<(class_ = "table-sub")>{transaction.customer_name}),
            td<>(strong<>{transaction_type_name(transaction.type)}, small<(class_ = "table-sub")>{item_name + " · " + weight}),
            td<(class_ = "num")>{format_rupiah(transaction.total)},
            td<>(templates::StatusBadge(status.first, status.second))
        );
    }
    if (transaction_rows.empty()) {
        transaction_rows = tr<>(td<(colspan = "4")>(div_<(class_ = "empty compact-empty")>(
            h4<>{"Belum ada transaksi"}, p<>{"Transaksi dalam cakupan akun ini akan muncul di sini."}
        )));
    }

    std::vector<const Employee *> visible_employees;
    for (const auto &employee : s.employees)
        if (can_view_employee(employee))
            visible_employees.push_back(&employee);
    if (std::none_of(visible_employees.begin(), visible_employees.end(), [&](const Employee *employee) {
            return employee->id == e.id;
        }))
        visible_employees.push_back(&e);

    std::vector<std::pair<const Employee *, long long>> team_values;
    for (const auto *employee : visible_employees) {
        long long value = 0;
        for (const auto *transaction : visible_transactions)
            if (transaction->employee_id == employee->id && transaction->status == TransactionStatus::Completed)
                value += transaction->total;
        team_values.emplace_back(employee, value);
    }
    std::sort(team_values.begin(), team_values.end(), [](const auto &left, const auto &right) {
        return left.second > right.second;
    });

    std::string team_rows;
    const auto  visible_team_count = std::min<std::size_t>(4, team_values.size());
    for (std::size_t index = 0; index < visible_team_count; ++index) {
        const auto &[employee, value]    = team_values[index];
        const auto        name_separator = employee->name.find(' ');
        const std::string initials       = employee->name.substr(0, 1) + employee->name.substr(name_separator + 1, 1);
        const auto        completed_count =
            std::count_if(visible_transactions.begin(), visible_transactions.end(), [&](const Transaction *transaction) {
                return transaction->employee_id == employee->id && transaction->status == TransactionStatus::Completed;
            });
        const std::string role_and_volume =
            employee->role == Role::Management
                ? "Management"
                : std::string(employee->role == Role::BranchLeader ? "Branch Leader" : "Branch Staff") + " · " +
                      std::to_string(completed_count) + " transaksi";

        team_rows += div_<(class_ = "team-row")>(
            mup::RuntimeAttr{"data-id=\"" + std::to_string(employee->id) + "\""},
            span<(class_ = "avatar avatar-small")>{initials},
            div_<>(strong<>{employee->name}, small<>{role_and_volume}),
            span<(class_ = "team-value")>{format_rupiah(value)}
        );
    }

    std::vector<const Attendance *> check_ins;
    for (const auto &attendance : s.attendances) {
        if (attendance.type != AttendanceType::CheckIn)
            continue;
        const auto *employee = employee_for(attendance.employee_id);
        if (employee && can_view_employee(*employee))
            check_ins.push_back(&attendance);
    }

    std::vector<const Branch *> visible_branches;
    if (e.role == Role::Management) {
        for (const auto &visible_branch : s.branches)
            visible_branches.push_back(&visible_branch);
    } else {
        visible_branches.push_back(&b);
    }
    if (visible_branches.empty())
        visible_branches.push_back(&b);

    double min_latitude  = visible_branches.front()->latitude;
    double max_latitude  = visible_branches.front()->latitude;
    double min_longitude = visible_branches.front()->longitude;
    double max_longitude = visible_branches.front()->longitude;
    for (const auto *visible_branch : visible_branches) {
        min_latitude  = std::min(min_latitude, visible_branch->latitude);
        max_latitude  = std::max(max_latitude, visible_branch->latitude);
        min_longitude = std::min(min_longitude, visible_branch->longitude);
        max_longitude = std::max(max_longitude, visible_branch->longitude);
    }
    for (const auto *attendance : check_ins) {
        min_latitude  = std::min(min_latitude, attendance->latitude);
        max_latitude  = std::max(max_latitude, attendance->latitude);
        min_longitude = std::min(min_longitude, attendance->longitude);
        max_longitude = std::max(max_longitude, attendance->longitude);
    }
    if (max_latitude - min_latitude < 0.004) {
        min_latitude -= 0.004;
        max_latitude += 0.004;
    }
    if (max_longitude - min_longitude < 0.004) {
        min_longitude -= 0.004;
        max_longitude += 0.004;
    }
    constexpr double tile_count        = 8192.0;
    constexpr double map_tile_x        = 6543.0;
    constexpr double map_tile_y        = 4252.0;
    constexpr double map_tile_width    = 3.0;
    constexpr double pi                = 3.14159265358979323846;
    const auto       longitude_to_tile = [=](double longitude) { return (longitude + 180.0) / 360.0 * tile_count; };
    const auto       latitude_to_tile  = [=](double latitude) {
        const double radians = latitude * pi / 180.0;
        return (1.0 - std::asinh(std::tan(radians)) / pi) / 2.0 * tile_count;
    };
    const auto coordinate_left = [&](double longitude) {
        return std::clamp((longitude_to_tile(longitude) - map_tile_x) / map_tile_width * 100.0, 1.0, 99.0);
    };
    const auto coordinate_top = [&](double latitude) {
        return std::clamp((latitude_to_tile(latitude) - map_tile_y) / map_tile_width * 100.0, 1.0, 99.0);
    };

    std::string map_markers;
    for (const auto *visible_branch : visible_branches) {
        const std::string position = "left:" + std::to_string(coordinate_left(visible_branch->longitude)) +
                                     "%;top:" + std::to_string(coordinate_top(visible_branch->latitude)) + "%;";
        map_markers +=
            span<>((class_ = "branch-coordinate-marker", style_ = position, title_ = visible_branch->name + " · cabang"), "◆");
    }
    for (const auto *attendance : check_ins) {
        const auto *employee = employee_for(attendance->employee_id);
        if (!employee)
            continue;
        const std::string position = "left:" + std::to_string(coordinate_left(attendance->longitude)) +
                                     "%;top:" + std::to_string(coordinate_top(attendance->latitude)) + "%;";
        const bool        late     = attendance->time >= "09:00";
        const std::string title    = employee->name + " · " + attendance->time + " · " + std::to_string(attendance->latitude) +
                                     ", " + std::to_string(attendance->longitude);
        map_markers += span<>(
            (class_ = std::string("map-pin real-coordinate-pin ") + (late ? "late-pin" : ""), style_ = position, title_ = title),
            "●"
        );
    }

    const std::string branch_caption  = e.role == Role::Management ? "Aktivitas seluruh jaringan" : b.name;
    const std::string branch_activity = e.role == Role::Management ? std::to_string(s.branches.size()) + " cabang dalam jaringan"
                                                                   : std::to_string(check_ins.size()) + " check-in dalam cakupan";
    const std::string transaction_value =
        s.successful_transaction_value.empty() ? format_rupiah(0) : s.successful_transaction_value;
    const std::string total_value = s.total_transaction_value.empty() ? transaction_value : s.total_transaction_value;
    const std::string delta = s.transaction_value_change.empty() ? "Ringkasan periode berjalan" : s.transaction_value_change;

    auto content = div_<>(
        div_<(class_ = "page-title-row")>(
            div_<>(
                span<(class_ = "eyebrow")>{date_label},
                h2<(class_ = "page-heading")>{"Selamat pagi, " + e.name + " 👋"},
                p<(class_ = "page-lead")>{"Berikut ringkasan operasional " + branch_caption + " hari ini."}
            ),
            a<(class_    = "btn primary",
               href      = "transactions/new",
               hx_get    = "transactions/new",
               hx_target = "#app-shell",
               hx_swap   = "outerHTML")>(span<>{"＋"}, "Transaksi Baru")
        ),
        div_<(class_ = "sync-hero")>(
            span<(class_ = "sync-symbol")>{"↻"},
            div_<>(
                strong<>{"Kesiapan sinkronisasi HTMX"},
                p<>{"Pembaruan lintas perangkat akan tampil setelah koneksi backend cabang diaktifkan."}
            ),
            span<(class_ = "pill live")>(span<(class_ = "dot")>{}, "Demo")
        ),
        div_<(class_ = "grid stats-4 dashboard-stats")>(
            templates::StatCard(
                "successful-transactions",
                "Transaksi berhasil",
                std::to_string(s.successful_transactions_count),
                e.role == Role::BranchLeader  ? "Cabang " + b.name
                : e.role == Role::BranchStaff ? "Dalam cabang penugasan"
                                              : "Seluruh jaringan ILE",
                "◆",
                ""
            ),
            templates::StatCard(
                "successful-transaction-value",
                "Nilai transaksi",
                transaction_value,
                "Total nilai transaksi berhasil",
                "◈",
                "gold"
            ),
            templates::StatCard(
                "pending-transactions",
                "Menunggu proses",
                std::to_string(s.pending_transaction_count),
                "Perlu ditindaklanjuti",
                "◷",
                ""
            ),
            templates::StatCard(
                "staff-attendance",
                "Kehadiran",
                s.staff_attendance_rate,
                e.role == Role::Management ? "Rekap seluruh karyawan dan cabang" : "Rekap sesuai cakupan peran",
                "♙",
                ""
            )
        ),
        div_<(class_ = "grid two dashboard-main-grid")>(
            section<(class_ = "card")>(
                header<(class_ = "card-head")>(
                    div_<>(
                        h3<>{"Transaksi per item"}, p<(class_ = "muted")>{"Item yang muncul dalam transaksi sesuai cakupan akun"}
                    ),
                    span<(class_ = "spacer")>{},
                    a<(href = "transactions", hx_get = "transactions", hx_target = "#app-shell", hx_swap = "outerHTML")>{
                        "Lihat semua →"
                    }
                ),
                div_<(class_ = "card-body")>(
                    div_<(class_ = "mini-chart-head")>(
                        strong<(class_ = "chart-total")>{total_value}, span<(class_ = "badge blue")>{delta}
                    ),
                    div_<(class_ = "chart-bars item-chart-bars", aria_label = "Jumlah transaksi per item")>{chart_bars},
                    div_<(class_ = "chart-legend")>(
                        span<>(i<(class_ = "legend-blue")>{}, " Jumlah transaksi"),
                        span<>(i<(class_ = "legend-gold")>{}, " Item paling sering")
                    )
                )
            ),
            section<(class_ = "card")>(
                header<(class_ = "card-head")>(
                    div_<>(h3<>{"Kehadiran tim"}, p<(class_ = "muted")>{"Check-in dari data absensi dalam cakupan akun"}),
                    span<(class_ = "spacer")>{},
                    a<(href = "attendance", hx_get = "attendance", hx_target = "#app-shell", hx_swap = "outerHTML")>{"Detail"}
                ),
                div_<(class_ = "card-body")>(
                    div_<(class_ = "attendance-map coordinate-map", aria_label = "Peta koordinat check-in")>(
                        img<(
                            class_  = "map-tile-base",
                            src     = "images/map-bandung-network.png",
                            alt     = "Peta jalan Bandung dari OpenStreetMap",
                            loading = "lazy"
                        )>,
                        span<(class_ = "map-axis-label axis-north")>{std::to_string(max_latitude)},
                        span<(class_ = "map-axis-label axis-south")>{std::to_string(min_latitude)},
                        span<(class_ = "map-axis-label axis-west")>{std::to_string(min_longitude)},
                        span<(class_ = "map-axis-label axis-east")>{std::to_string(max_longitude)},
                        map_markers,
                        div_<(class_ = "map-caption")>(
                            span<(class_ = "map-caption-icon")>{"⌖"},
                            span<>(strong<>{branch_caption}, small<>{branch_activity + " · © OpenStreetMap contributors"})
                        )
                    ),
                    div_<(class_ = "map-legend")>(
                        span<>(i<(class_ = "legend-dot green-dot")>{}, " Tepat waktu"),
                        span<>(i<(class_ = "legend-dot amber-dot")>{}, " Check-in setelah jadwal")
                    )
                )
            )
        ),
        div_<(class_ = "grid two")>(
            section<(class_ = "card")>(
                header<(class_ = "card-head")>(
                    h3<>{"Transaksi terbaru"},
                    span<(class_ = "spacer")>{},
                    a<(href = "transactions", hx_get = "transactions", hx_target = "#app-shell", hx_swap = "outerHTML")>{
                        "Semua transaksi →"
                    }
                ),
                div_<(class_ = "table-wrap dashboard-table")>(table<(class_ = "tbl")>(
                    thead<>(tr<>(th<>{"ID / Pelanggan"}, th<>{"Jenis / Item"}, th<>{"Nilai"}, th<>{"Status"})),
                    tbody<>{transaction_rows}
                ))
            ),
            section<(class_ = "card")>(
                header<(class_ = "card-head")>(
                    h3<>{"Ringkasan tim"},
                    span<(class_ = "spacer")>{},
                    a<(href = "performance", hx_get = "performance", hx_target = "#app-shell", hx_swap = "outerHTML")>{
                        "Lihat kinerja →"
                    }
                ),
                div_<(class_ = "card-body team-summary")>(
                    team_rows.empty() ? div_<(class_ = "empty compact-empty")>(
                                            h4<>{"Belum ada ringkasan tim"}, p<>{"Kinerja akan tampil setelah transaksi dicatat."}
                                        )
                                      : team_rows,
                    div_<(class_ = "alert-inline")>(
                        span<>{"✦"},
                        p<>{templates::StatusBadge(
                                s.pending_transaction_count > 0 ? "Perlu perhatian" : "Semua tertangani",
                                s.pending_transaction_count > 0 ? "amber" : "green"
                            ),
                            " " + std::to_string(s.pending_transaction_count) + " transaksi menunggu proses dalam cakupan ini."}
                    )
                )
            )
        ),
        div_<(class_ = "activity-footer")>(
            span<(class_ = "live-pulse")>{},
            "Pola pembaruan transaksi dan absensi menggunakan HTMX/WebSocket relatif",
            a<(href = "notifications", hx_get = "notifications", hx_target = "#app-shell", hx_swap = "outerHTML")>{
                "Pusat notifikasi"
            }
        )
    );

    return templates::AppShell("dashboard", "Ringkasan", "Pantau aktivitas dan performa cabang", content, e, b);
}
