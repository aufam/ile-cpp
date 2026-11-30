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

std::string Index();

int main() {
    Employee e{
        // [AI]: create test values
    };
    Branch b{
        // [AI]: create test values
    };
    Stats s{
        // [AI]: create test values
    };
    fmt::println("{}", templates::Index(templates::Dashboard(e, b, s)));
    return 0;


    boost::asio::io_context io;
    brb::Engine             engine{io};
    std::mutex              mtx;

    engine.use(brb::middlewares::logger{}, brb::middlewares::recover{}, brb::middlewares::static_files{.dir = "static"});

    const auto create_id = [&](brb::Context &c) {
        const std::string id = boost::uuids::to_string(boost::uuids::random_generator()());
        c.res().set(brb::field::set_cookie, fmt::format("ile_id={}; Max-Age=31536000; Path=\"\"", id));
        return id;
    };

    const auto get_id = [&](brb::Context &c) -> std::string {
        constexpr std::string_view key = "ile_id=";

        std::string_view cookie = c.req()[brb::field::cookie];
        const auto       pos    = cookie.find(key);
        if (pos == std::string_view::npos)
            return {};

        cookie.remove_prefix(pos + key.size());
        cookie = cookie.substr(0, cookie.find(';'));
        return std::string(cookie);
    };

    const auto require_form_urlencoded = brb::middlewares::require_content_type{
        .content_types = {"application/x-www-form-urlencoded"},
    };

    engine.route(brb::verb::get, "/", [&](brb::Context &c) -> brb::awaitable<void> {
        const auto id = get_id(c);
        if (id.empty()) {
            co_await c.redirect("login");
            co_return;
        }

        auto &res = c.response_string();
        res.set(brb::field::content_type, "text/html; charset=utf-8");
        res.body() = Index("TODO");
    });

    engine.route(brb::verb::get, "/login", [&](brb::Context &c) -> brb::awaitable<void> {
        auto &res = c.response_string();
        res.set(brb::field::content_type, "text/html; charset=utf-8");
        res.body() = Index(Login());
        co_return;
    });

    engine.route(brb::verb::post, "/login", require_form_urlencoded, [&](brb::Context &c) -> brb::awaitable<void> {
        auto r = boost::urls::parse_query(c.parser_string().get().body());
        if (!r) {
            auto &res = c.response_string();
            res.set(brb::field::content_type, "text/html; charset=utf-8");
            res.body() = "<div id=\"login-error\" hx-swap-oob=\"innerHTML\">" + r.error().message() + "</div>";
            co_return;
        }

        auto identity = r->get_or("identity");
        auto password = r->get_or("password");

        c.res().set(brb::field::location, "login");
        c.res().result(brb::status::see_other);
        co_return;
    });

    engine.route(brb::verb::post, "/logout", [&](brb::Context &c) -> brb::awaitable<void> {
        const auto id = get_id(c);
        if (!id.empty()) {
            // TODO remove id from users table
        }

        c.res().set(brb::field::location, "login");
        c.res().result(brb::status::see_other);
        co_return;
    });

    const auto run_opts = brb::Engine::run_opts{
        .host                 = "0.0.0.0",
        .port                 = 3000,
        .cancellation_signals = {SIGINT, SIGTERM},
    };
    boost::asio::co_spawn(io, engine.run(run_opts), boost::asio::detached);

    io.run();
}
