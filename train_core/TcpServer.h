#ifndef TCP_SERVER_H
#define TCP_SERVER_H

#include <string>
#include <vector>
#include <thread>
#include <mutex>
#include <atomic>

class TcpServer {
private:
    int server_fd;
    int port;
    std::atomic<bool> running;
    std::vector<int> client_sockets;
    std::mutex clients_mutex;
    std::thread listener_thread;

    void listenLoop();

public:
    TcpServer(int port);
    ~TcpServer();

    void start();
    void stop();
    void broadcast(const std::string& message);
};

#endif // TCP_SERVER_H
