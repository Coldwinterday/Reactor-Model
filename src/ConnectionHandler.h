#ifndef CONNECTION_HANDLER_H
#define CONNECTION_HANDLER_H

#include "Handler.h"

class Reactor;

class ConnectionHandler : public Handler {
private:
    Reactor* reactor;
    static const int BUFFER_SIZE = 4096;
    char buffer[BUFFER_SIZE];

public:
    ConnectionHandler(Reactor* r, int fd);
    ~ConnectionHandler();

    // 实现 Handler 虚函数
    void handleRead() override;
    void handleWrite() override;
    void handleError() override;
    void handleClose() override;
};

#endif // CONNECTION_HANDLER_H
