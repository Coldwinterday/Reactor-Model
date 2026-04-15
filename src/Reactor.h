#ifndef REACTOR_H
#define REACTOR_H

#include "EventDemultiplexer.h"
#include "Handler.h"
#include <map>
#include <cstdint>

class Reactor {
private:
    EventDemultiplexer demux;
    std::map<int, Handler*> handlers;
    bool running;

public:
    Reactor();
    ~Reactor();

    // 注册/注销 Handler
    void registerHandler(int fd, Handler* handler, uint32_t events);
    void unregisterHandler(int fd);

    // 修改监听事件
    void updateEvents(int fd, uint32_t events);

    // 启动事件循环
    void eventLoop();

    // 停止事件循环
    void stop();
};

#endif // REACTOR_H
