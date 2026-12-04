#include <boost/asio.hpp>
#include <boost/beast.hpp>
#include <boost/url.hpp>
#include <boost/uuid.hpp>
#include <boost/asio/experimental/concurrent_channel.hpp>

import brb;
import brb.static_files;
import fmt;
import ile;
import ile.templates;

int main() {
    const Branch dago{101, "Bandung — Dago", 1, -6.8897, 107.6131};
    const Branch buah_batu{102, "Bandung — Buah Batu", 40, -6.9532, 107.6301};
    const Branch antapani{103, "Bandung — Antapani", 41, -6.9142, 107.6602};
    const Branch cimahi{104, "Cimahi", 42, -6.8721, 107.5426};

    const Employee e{18, "EMP-018", "Rani Amelia", "", Role::BranchStaff, 101, 7200000};
    const Employee budi{1, "EMP-001", "Budi Santoso", "", Role::BranchLeader, 101, 11500000};
    const Employee nadia{24, "EMP-024", "Nadia Putri", "", Role::BranchStaff, 101, 6800000};
    const Employee dimas{31, "EMP-031", "Dimas Saputra", "", Role::BranchStaff, 101, 6900000};
    const Employee ayu{26, "EMP-026", "Ayu Lestari", "", Role::BranchStaff, 101, 6500000};
    const Employee fikri{38, "EMP-038", "Fikri Ramadhan", "", Role::BranchStaff, 101, 6400000};
    const Employee lina{40, "EMP-040", "Lina Permata", "", Role::BranchLeader, 102, 11200000};
    const Employee arif{46, "EMP-046", "Arif Hidayat", "", Role::BranchStaff, 102, 6600000};
    const Employee dedi{41, "EMP-041", "Dedi Kurniawan", "", Role::BranchLeader, 103, 11000000};
    const Employee mira{100, "EMP-100", "Mira Pratama", "", Role::Management, std::nullopt, 24000000};

    const auto transaction = [](long long         id,
                                long long         branch_id,
                                long long         employee_id,
                                long long         customer_id,
                                std::string       customer_name,
                                TransactionType   type,
                                TransactionStatus status,
                                std::string       number,
                                std::string       date,
                                long long         total,
                                TransactionItem   item) {
        Transaction value{};
        value.id                 = id;
        value.branch_id          = branch_id;
        value.employee_id        = employee_id;
        value.customer_id        = customer_id;
        value.customer_name      = std::move(customer_name);
        value.type               = type;
        value.status             = status;
        value.transaction_number = std::move(number);
        value.transaction_date   = std::move(date);
        value.subtotal           = total;
        value.discount           = 0;
        value.total              = total;
        value.paid_amount        = status == TransactionStatus::Completed ? total : 0;
        value.payment_status     = status == TransactionStatus::Completed ? PaymentStatus::Paid : PaymentStatus::Unpaid;
        value.items.push_back(std::move(item));
        if (status == TransactionStatus::Completed)
            value.payments.push_back(Payment{value.id, PaymentMethod::Cash, total});
        return value;
    };

    const std::vector<Transaction> transactions{
        transaction(
            20260842,
            dago.id,
            nadia.id,
            8402,
            "Siti Nurhaliza",
            TransactionType::Purchase,
            TransactionStatus::Pending,
            "TRX-2026-0842",
            "2026-11-30T09:32:00+07:00",
            8450000,
            TransactionItem{1, 18, 180, "Cincin Aurora", "18K", 3820, ItemCondition::Excellent, 0, 8450000}
        ),
        transaction(
            20260841,
            dago.id,
            dimas.id,
            8401,
            "Fajar Maulana",
            TransactionType::Purchase,
            TransactionStatus::Completed,
            "TRX-2026-0841",
            "2026-11-30T09:14:00+07:00",
            12200000,
            TransactionItem{2, 22, 220, "Kalung Senja", "22K", 5140, ItemCondition::Good, 0, 12200000}
        ),
        transaction(
            20260840,
            dago.id,
            e.id,
            8400,
            "Maya Puspita",
            TransactionType::Sale,
            TransactionStatus::Completed,
            "TRX-2026-0840",
            "2026-11-30T08:56:00+07:00",
            5775000,
            TransactionItem{3, 24, 240, "Emas batangan UBS", "24K · 5 gram", 5000, ItemCondition::Excellent, 0, 5775000}
        ),
        transaction(
            20260839,
            dago.id,
            e.id,
            8399,
            "Agus Setiawan",
            TransactionType::Sale,
            TransactionStatus::Completed,
            "TRX-2026-0839",
            "2026-11-30T08:21:00+07:00",
            4290000,
            TransactionItem{4, 18, 181, "Gelang Purnama", "18K", 1810, ItemCondition::Good, 0, 4290000}
        ),
        transaction(
            20260838,
            buah_batu.id,
            arif.id,
            8398,
            "Nur Aisyah",
            TransactionType::Purchase,
            TransactionStatus::Completed,
            "TRX-2026-0838",
            "2026-11-30T08:12:00+07:00",
            6115000,
            TransactionItem{5, 18, 182, "Perhiasan emas", "18K", 4010, ItemCondition::Standard, 0, 6115000}
        )
    };

    const std::vector<Attendance> attendance_events{
        Attendance{1, AttendanceType::CheckIn,  e.id,     "2026-11-30", "08:57", -6.8897, 107.6131},
        Attendance{2, AttendanceType::CheckIn,  nadia.id, "2026-11-30", "08:42", -6.8898, 107.6130},
        Attendance{3, AttendanceType::CheckIn,  dimas.id, "2026-11-30", "09:08", -6.8895, 107.6134},
        Attendance{4, AttendanceType::CheckIn,  budi.id,  "2026-11-30", "08:31", -6.8896, 107.6132},
        Attendance{5, AttendanceType::CheckOut, nadia.id, "2026-11-29", "17:12", -6.8898, 107.6130},
        Attendance{6, AttendanceType::CheckIn,  arif.id,  "2026-11-30", "08:50", -6.9532, 107.6301}
    };

    Stats s{};
    s.successful_transactions_count = 2;
    s.pending_transaction_count     = 0;
    s.successful_transaction_value  = "Rp 10.065.000";
    s.total_transaction_value       = "Rp 10.065.000";
    s.transaction_value_change      = "↑ 8,4% dibanding kemarin";
    s.staff_attendance_rate         = "100%";
    s.transactions                  = transactions;
    s.attendances                   = attendance_events;
    s.employees                     = {e, budi, nadia, dimas, ayu, fikri, lina, arif, dedi, mira};
    s.branches                      = {dago, buah_batu, antapani, cimahi};

    fmt::println("{}", templates::Index(templates::Dashboard(e, dago, s)));
    return 0;


    boost::asio::io_context io;
    brb::Engine             engine{io};
    [[maybe_unused]]
    std::mutex mtx;

    engine.use(brb::middlewares::logger{}, brb::middlewares::recover{}, brb::middlewares::static_files{.dir = "static"});

    const auto require_form_urlencoded = brb::middlewares::require_content_type{
        .content_types = {"application/x-www-form-urlencoded"},
    };

    engine.route(brb::verb::get, "/", [&](brb::Context &c) -> brb::awaitable<void> {
        const auto id = c.cookie("ile_id");
        if (id.empty()) {
            co_await c.redirect("login");
        } else {
            co_await c.redirect("dashboard");
        }
    });

    engine.route(brb::verb::get, "/login", [&](brb::Context &c) -> brb::awaitable<void> {
        co_await c.HTML(templates::Index(templates::Login()));
    });

    engine.route(brb::verb::post, "/login", require_form_urlencoded, [&](brb::Context &c) -> brb::awaitable<void> {
        auto r = boost::urls::parse_query(c.parser_string().get().body());
        if (!r)
            co_return co_await c.HTML(templates::LoginError(r.error().message(), true));

        auto id = c.cookie("ile_id");
        if (id.empty())
            id = boost::uuids::to_string(boost::uuids::random_generator()());

        c.set_cookie({
            .name    = "ile_id",
            .value   = id,
            .path    = "\"\"",
            .max_age = 31536000,
        });

        auto identity = r->get_or("identity");
        auto password = r->get_or("password");
        (void)identity;
        (void)password;

        co_await c.redirect("dashboard");
    });

    engine.route(brb::verb::post, "/logout", [&](brb::Context &c) -> brb::awaitable<void> {
        const auto id = c.cookie("ile_id");
        if (!id.empty()) {
            // TODO remove id from users table
        }

        co_await c.redirect("login");
    });

    engine.route(brb::verb::get, "/dashboard", [&](brb::Context &c) -> brb::awaitable<void> {
        co_await c.HTML(templates::Index(templates::Dashboard({}, {}, {})));
    });

    const auto run_opts = brb::Engine::run_opts{
        .host                 = "0.0.0.0",
        .port                 = 3000,
        .cancellation_signals = {SIGINT, SIGTERM},
    };
    boost::asio::co_spawn(io, engine.run(run_opts), boost::asio::detached);

    io.run();
}
