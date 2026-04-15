#include <iostream>
#include <string>
#include <cstring>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define SERVER_IP "127.0.0.1"
#define SERVER_PORT 8888
#define BUFFER_SIZE 1024

int main() {
    // 1. 创建套接字 (IPv4, TCP)
    int client_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (client_fd == -1) {
        perror("Socket creation failed");
        return -1;
    }

    // 2. 配置服务器地址信息
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    // 将点分十进制 IP 转换为网络字节序
    if (inet_pton(AF_INET, SERVER_IP, &server_addr.sin_addr) <= 0) {
        perror("Invalid address/ Address not supported");
        close(client_fd);
        return -1;
    }

    // 3. 连接服务器
    if (connect(client_fd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection Failed");
        close(client_fd);
        return -1;
    }

    std::cout << "--- 已连接到服务器 " << SERVER_IP << ":" << SERVER_PORT << " ---" << std::endl;

    std::string input_buffer;
    char recv_buffer[BUFFER_SIZE];

    // 4. 循环发送与接收
    while (true) {
        std::cout << "请输入发送信息：";
        std::getline(std::cin, input_buffer);

        // 输入 exit 退出
        if (input_buffer == "exit") {
            std::cout << "正在断开连接..." << std::endl;
            break;
        }

        if (input_buffer.empty()) continue;

        // 发送数据
        ssize_t bytes_sent = send(client_fd, input_buffer.c_str(), input_buffer.length(), 0);
        if (bytes_sent < 0) {
            perror("Send failed");
            break;
        }
        std::cout << "[发送]: " << input_buffer << std::endl;

        // 接收回显 (阻塞等待回应)
        memset(recv_buffer, 0, BUFFER_SIZE);
        ssize_t bytes_received = recv(client_fd, recv_buffer, BUFFER_SIZE - 1, 0);
        
        if (bytes_received > 0) {
            std::cout << "[接收回应]: " << recv_buffer << std::endl;
        } else if (bytes_received == 0) {
            std::cout << "服务器已关闭连接。" << std::endl;
            break;
        } else {
            perror("Recv failed");
            break;
        }
    }

    // 5. 关闭连接
    close(client_fd);
    return 0;
}