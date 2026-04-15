#include "ConnectionHandler.h"
#include "Reactor.h"
#include <iostream>
#include <cstring>
#include <unistd.h>
#include <errno.h>

ConnectionHandler::ConnectionHandler(Reactor* r, int fd) : Handler(fd), reactor(r) {
    std::memset(buffer, 0, BUFFER_SIZE);
}

ConnectionHandler::~ConnectionHandler() {
    if (fd != -1) {
        close(fd);
    }
}

void ConnectionHandler::handleRead() {
    // 读取数据
    int n = read(fd, buffer, BUFFER_SIZE - 1);

    if (n > 0) {
        buffer[n] = '\0';
        std::cout << "Received from fd " << fd << ": " << buffer;

        // 注册写事件，准备发送数据
        reactor->updateEvents(fd, EPOLLOUT);
    } else if (n == 0) {
        // 连接关闭
        std::cout << "Connection closed by client (fd=" << fd << ")" << std::endl;
        handleClose();
    } else {
        // 错误处理
        if (errno != EAGAIN && errno != EWOULDBLOCK) {
            std::cerr << "read() failed for fd " << fd << std::endl;
            handleError();
        }
    }
}

void ConnectionHandler::handleWrite() {
    // 发送数据（Echo）
    int n = write(fd, buffer, std::strlen(buffer));

    if (n > 0) {
        std::cout << "Sent to fd " << fd << ": " << buffer;
        std::memset(buffer, 0, BUFFER_SIZE);

        // 恢复读事件
        reactor->updateEvents(fd, EPOLLIN);
    } else if (n == -1) {
        if (errno != EAGAIN && errno != EWOULDBLOCK) {
            std::cerr << "write() failed for fd " << fd << std::endl;
            handleError();
        }
    }
}

void ConnectionHandler::handleError() {
    std::cerr << "Connection error (fd=" << fd << ")" << std::endl;
    handleClose();
}

void ConnectionHandler::handleClose() {
    std::cout << "Closing connection (fd=" << fd << ")" << std::endl;
    reactor->unregisterHandler(fd);
}
