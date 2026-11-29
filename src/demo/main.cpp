#include <boost/asio.hpp>
#include <boost/beast.hpp>
#include <boost/uuid.hpp>
#include <boost/asio/experimental/concurrent_channel.hpp>
#include <iostream>

import brb;
import brb.static_files;

std::string Index();

int main() {
    std::cout << Index() << std::endl;
}
