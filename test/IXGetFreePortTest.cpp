/*
 * IXGetFreePortTest.cpp
 * Copyright (c) 2026 Machine Zone, Inc. All rights reserved.
 */
#include <algorithm>
#include <catch_amalgamated.hpp>
#include <ixwebsocket/IXGetFreePort.h>
#include <ixwebsocket/IXNetSystem.h>
#include <ixwebsocket/IXSocket.h>
#include <vector>

TEST_CASE("getFreePort never returns a port that is being listened on", "[get_free_port]")
{
    std::vector<ix::socket_t> listeners;
    std::vector<int> busyPorts;
    for (int i = 0; i < 100; ++i)
    {
        const ix::socket_t fd = socket(AF_INET, SOCK_STREAM, 0);
        REQUIRE(fd >= 0);
        listeners.push_back(fd);

        struct sockaddr_in address = {};
        address.sin_family = AF_INET;
        address.sin_port = htons(0);
        address.sin_addr.s_addr = inet_addr("127.0.0.1");
        REQUIRE(bind(fd, (struct sockaddr*) &address, sizeof(address)) == 0);
        REQUIRE(listen(fd, 1) == 0);

        socklen_t length = sizeof(address);
        REQUIRE(getsockname(fd, (struct sockaddr*) &address, &length) == 0);
        busyPorts.push_back(ntohs(address.sin_port));
    }

    int collisions = 0;
    for (int i = 0; i < 5000; ++i)
    {
        const int port = ix::getFreePort();
        collisions += std::count(busyPorts.begin(), busyPorts.end(), port) != 0;
    }

    for (const ix::socket_t fd : listeners)
    {
        ix::Socket::closeSocket(fd);
    }
    REQUIRE(collisions == 0);
}
