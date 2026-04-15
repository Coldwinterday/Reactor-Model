#include "EventDemultiplexer.h"
#include <iostream>
#include <cstring>
#include <unistd.h>

EventDemultiplexer::EventDemultiplexer() {
    epfd = epoll_create1(0);
    if (epfd == -1) {
        std::cerr << "epoll_create1 failed" << std::endl;
    }
}

EventDemultiplexer::~EventDemultiplexer() {
    if (epfd != -1) {
        close(epfd);
    }
}

void EventDemultiplexer::add(int fd, uint32_t mask) {
    epoll_event ev;
    ev.events = mask;
    ev.data.fd = fd;

    if (epoll_ctl(epfd, EPOLL_CTL_ADD, fd, &ev) == -1) {
        std::cerr << "epoll_ctl ADD failed for fd " << fd << std::endl;
    }
}

void EventDemultiplexer::remove(int fd) {
    if (epoll_ctl(epfd, EPOLL_CTL_DEL, fd, nullptr) == -1) {
        std::cerr << "epoll_ctl DEL failed for fd " << fd << std::endl;
    }
}

void EventDemultiplexer::modify(int fd, uint32_t mask) {
    epoll_event ev;
    ev.events = mask;
    ev.data.fd = fd;

    if (epoll_ctl(epfd, EPOLL_CTL_MOD, fd, &ev) == -1) {
        std::cerr << "epoll_ctl MOD failed for fd " << fd << std::endl;
    }
}

std::vector<std::pair<int, uint32_t>> EventDemultiplexer::wait(int timeout) {
    std::vector<std::pair<int, uint32_t>> result;

    int nfds = epoll_wait(epfd, events, MAX_EVENTS, timeout);
    if (nfds == -1) {
        std::cerr << "epoll_wait failed" << std::endl;
        return result;
    }

    for (int i = 0; i < nfds; ++i) 
    {
        int fd     = events[i].data.fd,
            event = events[i].events;
        result.push_back({fd, event});
    }

    return result;
}
