---
name: Reactor 高性能网络模型项目
description: Linux C++ Reactor 模式实现，基于epoll的事件驱动网络框架
type: project
---

## 项目概述

**目标**：实现一个基于Reactor模式的高性能网络服务器框架

**核心技术栈**：
- Linux epoll（事件多路复用）
- C++11+
- 线程池（可选）
- 主从Reactor架构（可选）

---

## 架构设计方案

### 核心组件（必做）

```
EventDemultiplexer（事件分离器）
    ↓ 封装epoll
    ↓
Reactor（反应器）
    ├─ 事件循环（eventLoop）
    ├─ fd→Handler映射表
    └─ 事件分发逻辑
    ↓
Handler体系
    ├─ Handler（抽象基类）
    │   ├─ handleRead()
    │   ├─ handleWrite()
    │   ├─ handleError()
    │   └─ handleClose()
    ├─ Acceptor（接受新连接）
    └─ ConnectionHandler（处理客户端）
```

### 加分方案（选做）

**方案A：多线程 + 线程池**
- 主线程：Reactor事件循环
- 工作线程池：处理业务逻辑
- 线程安全：使用互斥锁保护共享资源

**方案B：主从Reactor**
- 主Reactor：监听listenfd，接受新连接
- 从Reactor池：管理普通连接的读写事件
- 负载均衡：轮询分配连接到从Reactor

---

## 实现步骤

### 第1步：EventDemultiplexer（事件分离器）
- 封装epoll_create、epoll_ctl、epoll_wait
- 提供add/remove/modify事件的接口
- 返回就绪事件列表

### 第2步：Reactor（反应器）
- 维护fd→Handler映射（map或unordered_map）
- 实现eventLoop()死循环
- 调用EventDemultiplexer获取就绪事件
- 根据事件类型调用Handler回调

### 第3步：Handler体系
- Handler抽象基类：定义4个虚函数
- Acceptor：accept新连接，创建ConnectionHandler
- ConnectionHandler：实现Echo或简单收发

### 第4步：主程序
- 创建Reactor
- 创建Acceptor并注册到Reactor
- 启动eventLoop()

---

## 代码结构

```
reactor/
├── CMakeLists.txt
├── src/
│   ├── EventDemultiplexer.h/cpp
│   ├── Reactor.h/cpp
│   ├── Handler.h/cpp
│   ├── Acceptor.h/cpp
│   ├── ConnectionHandler.h/cpp
│   └── main.cpp
└── test/
    └── client_test.cpp
```

---

## 关键实现细节

### EventDemultiplexer
```cpp
class EventDemultiplexer {
    int epfd;
    epoll_event events[MAX_EVENTS];
    
    void add(int fd, uint32_t events);
    void remove(int fd);
    void modify(int fd, uint32_t events);
    vector<pair<int, uint32_t>> wait(int timeout);
};
```

### Reactor
```cpp
class Reactor {
    map<int, Handler*> handlers;
    EventDemultiplexer demux;
    
    void registerHandler(int fd, Handler* h, uint32_t events);
    void unregisterHandler(int fd);
    void eventLoop();
};
```

### Handler体系
```cpp
class Handler {
    virtual void handleRead() = 0;
    virtual void handleWrite() = 0;
    virtual void handleError() = 0;
    virtual void handleClose() = 0;
};

class Acceptor : public Handler {
    // 监听socket，accept新连接
};

class ConnectionHandler : public Handler {
    // 处理客户端读写
};
```

---

## 测试方案

**基础测试**：
- 单客户端连接、发送数据、接收Echo
- 多客户端并发连接
- 连接关闭处理

**压力测试**：
- 1000+并发连接
- 高频率读写
- 监控内存和CPU使用

---

## 评分对标

| 项目 | 权重 | 实现方案 |
|------|------|--------|
| 功能完整度 | 50% | EventDemultiplexer + Reactor + Handler体系 |
| 代码质量 | 20% | 清晰的类设计、合理注释、无内存泄漏 |
| 加分项 | 30% | 多线程/主从Reactor/定时器 |

---

## 编译运行

```bash
# 编译
mkdir build && cd build
cmake ..
make

# 运行服务器
./reactor_server

# 测试客户端（另一终端）
nc localhost 8888
# 或
telnet localhost 8888
```

---

## 关键难点

1. **epoll事件处理**：正确处理EPOLLIN、EPOLLOUT、EPOLLERR
2. **fd管理**：避免fd泄漏，正确关闭连接
3. **线程安全**：多线程场景下的数据竞争
4. **内存管理**：Handler对象的生命周期管理
5. **事件循环**：正确处理边界条件和异常

---

## 参考资源

- Linux man: epoll(7), epoll_ctl(2), epoll_wait(2)
- 《Linux高性能服务器编程》- 游双
- muduo网络库（参考实现）
