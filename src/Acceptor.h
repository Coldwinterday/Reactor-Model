#ifndef ACCEPTOR_H
#define ACCEPTOR_H

#include "Handler.h"

class Reactor;

class Acceptor : public Handler {
private:
    Reactor* reactor;
    int port;

public:
    Acceptor(Reactor* r, int p);
    ~Acceptor();

    bool listen();

    // 实现 Handler 虚函数
    void handleRead() override;
    void handleWrite() override {}
    void handleError() override;
    void handleClose() override;
};

#endif // ACCEPTOR_H
