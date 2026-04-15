#ifndef EVENT_DEMULTIPLEXER_H
#define EVENT_DEMULTIPLEXER_H

#include <vector>
#include <utility>
#include <sys/epoll.h>

class EventDemultiplexer {
private:
    int epfd;
    static const int MAX_EVENTS = 1024;
    epoll_event events[MAX_EVENTS];

public:
    EventDemultiplexer();
    ~EventDemultiplexer();

    void add(int fd, uint32_t mask);
    void remove(int fd);
    void modify(int fd, uint32_t mask);

    // 返回 {fd, 事件类型} 的就绪列表
    std::vector<std::pair<int, uint32_t>> wait(int timeout = -1);
};

#endif // EVENT_DEMULTIPLEXER_H
