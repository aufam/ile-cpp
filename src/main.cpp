#include <boost/asio.hpp>
#include <boost/beast.hpp>
#include <boost/url.hpp>
#include <boost/uuid.hpp>
#include <iostream>

import brb;
import brb.static_files;
import brb.multipart;
import cpx;
import fmt;
import ile;

int main() {
    boost::asio::io_context io;
    brb::Engine             engine{io};

    ile::Repository repo = {"database.db", 8};

    const auto logger = brb::middlewares::logger{};

    const auto recover = [](brb::Context &c) -> brb::awaitable<void> {
        try {
            co_await c.next();
        } catch (std::invalid_argument &e) {
            auto &res = c.response_string();
            res.set(brb::field::content_type, "text/html; charset=utf-8");
            res.body() = ile::html::Toast(e.what());
        } catch (boost::system::system_error &e) {
            c.res().result(brb::status::internal_server_error);
            c.res().reason(e.code().message());
        } catch (std::exception &e) {
            c.res().result(brb::status::internal_server_error);
            std::cerr << "recover: " << e.what() << std::endl;
        } catch (...) {
            c.res().result(brb::status::internal_server_error);
            std::cerr << "recover: " << "unknown error" << std::endl;
        }
    };

    const auto static_files = brb::middlewares::static_files{
        .dir = "static",
    };

    const auto form_urlencoded = brb::middlewares::require_content_type{
        .content_types = {"application/x-www-form-urlencoded"},
    };

    const auto form_multipart = brb::middlewares::require_content_type{
        .content_types = {"multipart/form-data"},
    };

    const auto session = [&](brb::Context &c) -> brb::awaitable<void> {
        std::string session_id = c.cookie("ile");
        if (session_id.empty())
            co_return co_await c.redirect("login");

        c.set("session_id", session_id);
        c.set("employee", co_await repo.get_employee(session_id));
        co_await c.next();
    };

    engine.use(logger, recover, static_files);

    engine.GET("/", session, [&](brb::Context &c) -> brb::awaitable<void> {
        co_await c.redirect(ile::to_string(co_await repo.get_last_page(c.get("session_id"))));
    });

    engine.GET("/login", [&](brb::Context &c) -> brb::awaitable<void> { co_await c.HTML(ile::html::Login()); });

    engine.POST("/login", form_urlencoded, [&](brb::Context &c) -> brb::awaitable<void> {
        auto r = boost::urls::parse_query(co_await c.body_string());
        if (!r)
            co_return co_await c.HTML(ile::html::Toast("invalid request"));

        std::string session_id = c.cookie("ile");
        if (!session_id.empty())
            co_await repo.logout(session_id); // delete existing

        session_id = co_await repo.login(r->get_or("identity"), r->get_or("password"));

        c.set_cookie({
            .name  = "ile",
            .value = session_id,
        });

        auto page = ile::to_string(co_await repo.get_last_page(session_id));
        c.res().set("HX-Redirect", page);
    });

    engine.GET("/logout", session, [&](brb::Context &c) -> brb::awaitable<void> {
        co_await repo.logout(c.get("session_id"));
        co_await c.redirect("login");
    });

    engine.GET("/dashboard", session, [&](brb::Context &c) -> brb::awaitable<void> {
        auto &e = c.get<ile::Employee>("employee");
        auto  b = e.branch_id == 0 ? ile::Branch{} : co_await repo.get_branch(e.branch_id);
        co_await c.HTML(ile::html::Dashboard(e, b));
    });

    engine.GET("/transactions", session, [&](brb::Context &c) -> brb::awaitable<void> {
        auto  id = c.url.params().get_or("id", "");
        auto &e  = c.get<ile::Employee>("employee");
        auto  b  = co_await repo.get_branch(e.branch_id);
        if (id.empty()) {
            auto l = co_await repo.get_transactions(e);
            co_await c.HTML(ile::html::Transactions(e, b, l));
        } else {
            auto r  = co_await repo.get_transaction(e, std::stoi(id));
            auto it = co_await repo.get_catalog_items();
            co_await c.HTML(ile::html::TransactionDetail(e, b, r, it));
        }
    });

    engine.GET("/attendance", session, [&](brb::Context &c) -> brb::awaitable<void> {
        auto  mode = c.url.params().get_or("mode", "");
        auto &e    = c.get<ile::Employee>("employee");
        auto  b    = e.branch_id == 0 ? ile::Branch{} : co_await repo.get_branch(e.branch_id);
        co_await c.HTML(ile::html::Attendance(e, b, mode));
    });

    engine.GET("/presentation", session, [&](brb::Context &c) -> brb::awaitable<void> {
        auto  id = c.url.params().get_or("id", "");
        auto &e  = c.get<ile::Employee>("employee");
        if (id.empty()) {
            auto b = co_await repo.get_branch(e.branch_id);
            auto l = co_await repo.get_transactions(e);
            co_await c.HTML(ile::html::Presentation(e, b, l));
        } else {
            auto t = co_await repo.get_transaction(e, std::stoi(id));
            co_await c.HTML(ile::html::CustomerPresentation(t));
        }
    });

    engine.GET("/prices", session, [&](brb::Context &c) -> brb::awaitable<void> {
        auto &e = c.get<ile::Employee>("employee");
        auto  b = e.branch_id == 0 ? ile::Branch{} : co_await repo.get_branch(e.branch_id);
        auto  l = co_await repo.get_price_branches(e);

        const auto selected_branch = e.role == ile::Role::Management || e.role == ile::Role::HR ? l.front().id : e.branch_id;
        const auto price_list      = co_await repo.get_branch_price_list(e, selected_branch);

        co_await c.HTML(ile::html::Prices(e, b, l, price_list));
    });

    engine.GET("/ws/dashboard", session, [&](brb::Context &c) -> brb::awaitable<void> {
        if (!brb::ws::is_upgrade(c.parser_empty().get())) {
            c.res().result(brb::status::bad_request);
            co_return;
        }

        auto ws = std::make_shared<brb::ws_stream>(std::move(*c.stream));
        co_await ws->async_accept(c.parser_empty().get());

        engine.add(ws);
        cpx::defer cleanup = [&]() { engine.remove(ws); };

        auto &e = c.get<ile::Employee>("employee");
        auto  b = e.branch_id == 0 ? ile::Branch{} : co_await repo.get_branch(e.branch_id);

        const auto data = co_await repo.get_dashboard_data(e);

        switch (e.role) {
        case ile::Role::BranchStaff:
            co_await ws->async_write(brb::buffer(ile::html::MyTransactions(data.transactions_today)));
            co_await ws->async_write(brb::buffer(ile::html::MyPurchases(data.purchases_today, data.purchase_total_today)));
            co_await ws->async_write(brb::buffer(ile::html::MySales(data.sales_today, data.sale_total_today)));
            co_await ws->async_write(brb::buffer(ile::html::MyQueue(data.pending_transactions_today)));
            co_await ws->async_write(brb::buffer(ile::html::TransactionActivity(data.transaction_activity)));
            co_await ws->async_write(
                brb::buffer(ile::html::PersonalAttendance(data.employee_checked_in, data.employee_check_in_time))
            );
            break;
        case ile::Role::BranchLeader:
            co_await ws->async_write(brb::buffer(ile::html::TotalTransactions(data.transactions_today)));
            co_await ws->async_write(brb::buffer(ile::html::PurchaseSummary(data.purchases_today, data.purchase_total_today)));
            co_await ws->async_write(brb::buffer(ile::html::SaleSummary(data.sales_today, data.sale_total_today)));
            co_await ws->async_write(brb::buffer(ile::html::PendingTransactions(data.pending_transactions_today)));
            co_await ws->async_write(brb::buffer(ile::html::TransactionActivity(data.transaction_activity)));
            co_await ws->async_write(
                brb::buffer(ile::html::AttendanceSummary(data.present_employees, data.scheduled_employees, data.late_checkins))
            );
            break;
        case ile::Role::Management:
            co_await ws->async_write(brb::buffer(ile::html::TotalTransactions(data.transactions_today)));
            co_await ws->async_write(brb::buffer(ile::html::ActiveBranches(data.active_branches, data.total_branches)));
            co_await ws->async_write(brb::buffer(ile::html::PurchaseSummary(data.purchases_today, data.purchase_total_today)));
            co_await ws->async_write(brb::buffer(ile::html::SaleSummary(data.sales_today, data.sale_total_today)));
            co_await ws->async_write(brb::buffer(ile::html::PendingTransactions(data.pending_transactions_today)));
            co_await ws->async_write(brb::buffer(ile::html::TransactionActivity(data.transaction_activity)));
            co_await ws->async_write(
                brb::buffer(ile::html::AttendanceSummary(data.present_employees, data.scheduled_employees, data.late_checkins))
            );
            break;
        case ile::Role::HR:
            co_await ws->async_write(brb::buffer(ile::html::TotalEmployees(data.total_employees)));
            co_await ws->async_write(brb::buffer(ile::html::PresentEmployees(data.present_employees, data.scheduled_employees)));
            co_await ws->async_write(brb::buffer(ile::html::LateCheckIns(data.late_checkins)));
            co_await ws->async_write(brb::buffer(ile::html::MissingCheckIns(data.missing_checkins)));
            co_await ws->async_write(brb::buffer(ile::html::AttendanceActivity(data.attendance_activity)));
            co_await ws->async_write(
                brb::buffer(ile::html::AttendanceSummary(data.present_employees, data.scheduled_employees, data.late_checkins))
            );
            break;
        }

        while (!engine.is_stopped()) {
            brb::flat_buffer buf;
            try {
                co_await ws->async_read(buf);
            } catch (const boost::system::system_error &) {
                break;
            }

            // TODO
        }
    });

    engine.POST("/api/upload/image", form_multipart, [&](brb::Context &c) -> brb::awaitable<void> {
        brb::multipart::Reader r(c);

        std::string ret = "uploaded";
        while (true) {
            auto opart = co_await r.next();
            if (!opart.has_value()) {
                ret = "no image specified";
                break;
            }

            auto &part = *opart;

            auto [_, name, _] = part.disposition();
            if (name != "face") {
                continue;
            }

            std::string filename = boost::uuids::to_string(boost::uuids::random_generator()());
            std::string file_ext(brb::file_extension(part.headers[brb::field::content_type]));

            // move the file to designated file
            auto _ = part.body_file("static/images/" + filename + "." + file_ext);
            break;
        }

        co_await c.HTML(ret); // TODO: wrap in hx-partial
    });

    engine.POST("/api/face/similarity", form_multipart, session, [&](brb::Context &c) -> brb::awaitable<void> {
        brb::multipart::Reader r(c);

        std::string ret = "uploaded";
        while (true) {
            auto opart = co_await r.next();
            if (!opart.has_value()) {
                ret = "no face specified";
                co_return;
            }

            auto &part = *opart;

            auto [type, name, filename] = part.disposition();
            if (name != "face") {
                continue;
            }

            // get body as string
            auto _ = part.body_string();
            // auto &employee = c.get<ile::Employee>("employee");
            // NOTE: we will do this later
            break;
        }

        co_await c.HTML(ret); // TODO: wrap in hx-partial
    });

    // TODO: other pages

    const auto run_opts = brb::Engine::run_opts{
        .host                 = "0.0.0.0",
        .port                 = 3000,
        .cancellation_signals = {SIGINT, SIGTERM},
    };
    boost::asio::co_spawn(io, engine.run(run_opts), boost::asio::detached);

    io.run();
}
