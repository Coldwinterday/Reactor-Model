#include "Reactor.h"
#include <iostream>

Reactor::Reactor() : running(false) {}

Reactor::~Reactor() {
    // 清理所有 handlers
    for (auto& pair : handlers) {
        delete pair.second;
    }
    handlers.clear();
}

void Reactor::registerHandler(int fd, Handler* handler, uint32_t events) {
    if (handlers.find(fd) != handlers.end()) {
        std::cerr << "Handler for fd " << fd << " already exists" << std::endl;
        return;
    }

    handler->setFd(fd);
    handlers[fd] = handler;
    demux.add(fd, events);
}

void Reactor::unregisterHandler(int fd) {
    auto it = handlers.find(fd);
    if (it != handlers.end()) {
        demux.remove(fd);
        delete it->second;
        handlers.erase(it);
    }
}

void Reactor::updateEvents(int fd, uint32_t events) {
    auto it = handlers.find(fd);
    if (it != handlers.end()) {
        demux.modify(fd, events);
    }
}

void Reactor::eventLoop() {
    running = true;
    std::cout << "Reactor event loop started" << std::endl;

    while (running) {
        auto readyEvents = demux.wait(1000);  // 1 second timeout

        for (const auto& event : readyEvents) {
            int fd = event.first;
            uint32_t events = event.second;

            auto it = handlers.find(fd);
            if (it == handlers.end()) {
                continue;
            }

            Handler* handler = it->second;

            // 处理可读事件
            if (events & EPOLLIN) {
                handler->handleRead();
            }

            // 处理可写事件
            if (events & EPOLLOUT) {
                handler->handleWrite();
            }

            // 处理错误事件
            if (events & EPOLLERR) {
                handler->handleError();
            }

            // 处理连接关闭事件
            if (events & EPOLLHUP) {
                handler->handleClose();
            }
        }
    }

    std::cout << "Reactor event loop stopped" << std::endl;
}

void Reactor::stop() {
    running = false;
}
