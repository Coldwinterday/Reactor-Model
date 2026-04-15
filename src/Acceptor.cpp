#include "Acceptor.h"
#include "Reactor.h"
#include "ConnectionHandler.h"
#include <iostream>
#include <cstring>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <fcntl.h>

Acceptor::Acceptor(Reactor* r, int p) : reactor(r), port(p) {
    fd = -1;
}

Acceptor::~Acceptor() {
    if (fd != -1) {
        close(fd);
    }
}

bool Acceptor::listen() {
    // 创建监听 socket
    fd = socket(AF_INET, SOCK_STREAM, 0);
    if (fd == -1) {
        std::cerr << "socket() failed" << std::endl;
        return false;
    }

    // 设置 SO_REUSEADDR
    int opt = 1;
    if (setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) == -1) {
        std::cerr << "setsockopt() failed" << std::endl;
        close(fd);
        return false;
    }

    // 设置非阻塞
    int flags = fcntl(fd, F_GETFL, 0);
    if (fcntl(fd, F_SETFL, flags | O_NONBLOCK) == -1) {
        std::cerr << "fcntl() failed" << std::endl;
        close(fd);
        return false;
    }

    // 绑定地址
    struct sockaddr_in addr;
    std::memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_ANY);
    addr.sin_port = htons(port);

    if (bind(fd, (struct sockaddr*)&addr, sizeof(addr)) == -1) {
        std::cerr << "bind() failed" << std::endl;
        close(fd);
        return false;
    }

    // 开始监听
    if (::listen(fd, 128) == -1) {
        std::cerr << "listen() failed" << std::endl;
        close(fd);
        return false;
    }

    std::cout << "Listening on port " << port << std::endl;
    return true;
}

void Acceptor::handleRead() {
    // 接受新连接
    struct sockaddr_in client_addr;
    socklen_t client_addr_len = sizeof(client_addr);

    int client_fd = accept(fd, (struct sockaddr*)&client_addr, &client_addr_len);
    if (client_fd == -1) {
        if (errno != EAGAIN && errno != EWOULDBLOCK) {
            std::cerr << "accept() failed" << std::endl;
        }
        return;
    }

    // 设置非阻塞
    int flags = fcntl(client_fd, F_GETFL, 0);
    if (fcntl(client_fd, F_SETFL, flags | O_NONBLOCK) == -1) {
        std::cerr << "fcntl() failed for client fd" << std::endl;
        close(client_fd);
        return;
    }

    std::cout << "New connection from " << inet_ntoa(client_addr.sin_addr)
              << ":" << ntohs(client_addr.sin_port) << " (fd=" << client_fd << ")" << std::endl;

    // 创建 ConnectionHandler 并注册到 Reactor
    ConnectionHandler* handler = new ConnectionHandler(reactor, client_fd);
    reactor->registerHandler(client_fd, handler, EPOLLIN);
}

void Acceptor::handleError() {
    std::cerr << "Acceptor error" << std::endl;
}

void Acceptor::handleClose() {
    std::cerr << "Acceptor closed" << std::endl;
    if (fd != -1) {
        close(fd);
        fd = -1;
    }
}
