#include <boost/asio.hpp>
#include <boost/beast.hpp>
#include <boost/uuid.hpp>
#include <boost/asio/experimental/concurrent_channel.hpp>
#include <iostream>

import brb;
import brb.static_files;
import fmt;

std::string Index();

int main() {
    boost::asio::io_context io;
    brb::Engine             engine{io};
    std::mutex              mtx;

    engine.use(brb::middlewares::logger{}, brb::middlewares::recover{}, brb::middlewares::static_files{.dir = "static"});

    const auto create_id = [&](brb::Context &c) {
        const std::string id = boost::uuids::to_string(boost::uuids::random_generator()());
        c.res().set(brb::field::set_cookie, fmt::format("ile_id={}; Max-Age=31536000; Path=/", id));
        return id;
    };

    engine.route(brb::verb::get, "/login", [](brb::Context &c) -> brb::awaitable<void> {


    });
}
