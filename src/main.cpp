#include <boost/asio.hpp>
#include <boost/beast.hpp>
#include <boost/url.hpp>
#include <boost/uuid.hpp>

import brb;
import brb.static_files;
import brb.multipart;
import fmt;
import ile;

int main() {
    boost::asio::io_context io;
    brb::Engine             engine{io};

    ile::Repository repo = {
        .conn = ile::Repository::Connection("database.db"),
        .mtx  = {},
    };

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

    const auto string_body = brb::middlewares::request_reader{
        .string_body = true,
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
        c.set("employee", repo.get_employee(session_id));
        co_await c.next();
    };

    engine.use(logger, recover, static_files);

    engine.GET("/", session, [&](brb::Context &c) -> brb::awaitable<void> {
        co_await c.redirect(ile::to_string(repo.get_last_page(c.get("session_id"))));
    });

    engine.GET("/login", [&](brb::Context &c) -> brb::awaitable<void> { co_await c.HTML(ile::html::Login()); });

    engine.POST("/login", form_urlencoded, string_body, [&](brb::Context &c) -> brb::awaitable<void> {
        auto r = boost::urls::parse_query(c.parser_string().get().body());
        if (!r)
            co_return co_await c.HTML(ile::html::Toast("invalid request"));

        std::string session_id = c.cookie("ile");
        if (!session_id.empty())
            repo.logout(session_id); // delete existing

        fmt::println("{}{}", r->get_or("identity"), r->get_or("password"));
        session_id = repo.login(r->get_or("identity"), r->get_or("password"));

        c.set_cookie({
            .name  = "ile",
            .value = session_id,
        });

        co_await c.redirect(ile::to_string(repo.get_last_page(session_id)));
    });

    engine.POST("/logout", session, [&](brb::Context &c) -> brb::awaitable<void> {
        repo.logout(c.get("session_id"));
        co_await c.redirect("login");
    });

    engine.POST("/api/upload/image", form_multipart, [&](brb::Context &c) -> brb::awaitable<void> {
        brb::multipart::Reader r(c);

        std::string ret = "uploaded";
        int         cnt = 0;
        while (true) {
            fmt::println("cnt={}", cnt++);
            auto opart = co_await r.next();
            if (!opart.has_value()) {
                ret = "no image specified";
                break;
            }

            auto &part = *opart;

            fmt::println("dis={}", part.headers[brb::field::content_disposition]);
            auto [name, params, _] = brb::parse_options_header(part.headers[brb::field::content_disposition]);
            if (name != "image") {
                continue;
            }
            if (params["filename"].empty()) {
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

            auto [name, params, _] = brb::parse_options_header(part.headers[brb::field::content_disposition]);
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
