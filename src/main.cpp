#include "Reactor.h"
#include "Acceptor.h"
#include <iostream>
#include <signal.h>

Reactor* g_reactor = nullptr;

void signalHandler(int sig) {
    if (sig == SIGINT) {
        std::cout << "\nReceived SIGINT, stopping reactor..." << std::endl;
        if (g_reactor) {
            g_reactor->stop();
        }
    }
}

int main() {
    // 注册信号处理
    signal(SIGINT, signalHandler);

    Reactor reactor;
    g_reactor = &reactor;

    Acceptor acceptor(&reactor, 8888);

    if (!acceptor.listen()) {
        std::cerr << "Failed to listen" << std::endl;
        return 1;
    }

    reactor.registerHandler(acceptor.getFd(), &acceptor, EPOLLIN);
    reactor.eventLoop();

    std::cout << "Server stopped" << std::endl;
    return 0;
}
