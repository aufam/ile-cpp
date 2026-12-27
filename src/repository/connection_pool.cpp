module;

#include <boost/asio.hpp>

module ile;
import cpx.sqlite;

ile::ConnectionPool::ConnectionPool(const std::string &filepath, size_t n) {
    auto stmt = cpx::sql::Statement<>{
        "PRAGMA foreign_keys = ON;"
        "PRAGMA busy_timeout = 5000;",
    };
    conns.reserve(n);
    for (size_t i = 0; i < n; ++i) {
        auto ptr = std::make_unique<cpx::sqlite3::Connection>(filepath);
        (*ptr)(stmt);
        available.push(ptr.get());
        conns.emplace_back(std::move(ptr));
    }
}

boost::asio::awaitable<std::pair<cpx::sqlite3::Connection &, ile::ConnectionPool::Releaser>> ile::ConnectionPool::acquire() {
    auto ex = co_await boost::asio::this_coro::executor;
    for (;;) {
        {
            std::lock_guard lock(mtx);

            if (!available.empty()) {
                auto *conn = available.front();
                available.pop();

                co_return std::pair<cpx::sqlite3::Connection &, Releaser>{
                    *conn, Releaser{*this, *conn}
                };
            }
        }

        auto timer = std::make_shared<boost::asio::steady_timer>(ex);
        timer->expires_at(std::chrono::steady_clock::time_point::max());

        {
            std::lock_guard lock(mtx);

            if (!available.empty()) {
                continue;
            }

            waiters.emplace_back(timer);
        }

        boost::system::error_code ec;
        co_await timer->async_wait(boost::asio::redirect_error(ec));

        // Timer cancellation means a connection was released.
        // Retry because another coroutine may acquire it first.
    }
}

void ile::ConnectionPool::Releaser::operator()() {
    std::vector<std::shared_ptr<boost::asio::steady_timer>> waiters;
    {
        std::lock_guard lock(pool.mtx);

        pool.available.push(&conn);

        for (auto &weak : pool.waiters) {
            if (auto waiter = weak.lock()) {
                waiters.push_back(std::move(waiter));
            }
        }

        pool.waiters.clear();
    }

    for (auto &waiter : waiters) {
        waiter->cancel();
    }
}
