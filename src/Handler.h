#ifndef HANDLER_H
#define HANDLER_H

class Handler {
protected:
    int fd;

public:
    Handler(int fd = -1) : fd(fd) {}
    virtual ~Handler() {}

    int getFd() const { return fd; }
    void setFd(int f) { fd = f; }

    // 四个核心虚函数
    virtual void handleRead() = 0;
    virtual void handleWrite() = 0;
    virtual void handleError() = 0;
    virtual void handleClose() = 0;
};

#endif // HANDLER_H
