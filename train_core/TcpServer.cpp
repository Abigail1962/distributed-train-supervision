#include "TcpServer.h"
#include <iostream>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <algorithm>

TcpServer::TcpServer(int port) : port(port), running(false) {}

TcpServer::~TcpServer() {
    stop();
}

void TcpServer::start() {
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == 0) {
        std::cerr << "[Server] Socket creation failed" << std::endl;
        return;
    }

    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    struct sockaddr_in address;
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(port);

    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        std::cerr << "[Server] Bind failed" << std::endl;
        return;
    }

    if (listen(server_fd, 3) < 0) {
        std::cerr << "[Server] Listen failed" << std::endl;
        return;
    }

    running = true;
    listener_thread = std::thread(&TcpServer::listenLoop, this);
    std::cout << "[Server] Listening on TCP port " << port << std::endl;
}

void TcpServer::listenLoop() {
    while (running) {
        struct sockaddr_in client_address;
        socklen_t client_len = sizeof(client_address);
        int new_socket = accept(server_fd, (struct sockaddr *)&client_address, &client_len);
        
        if (new_socket >= 0) {
            std::lock_guard<std::mutex> lock(clients_mutex);
            client_sockets.push_back(new_socket);
            std::cout << "[Server] New client connected. Total clients: " << client_sockets.size() << std::endl;
        }
    }
}

void TcpServer::broadcast(const std::string& message) {
    std::lock_guard<std::mutex> lock(clients_mutex);
    std::string payload = message + "\n";
    
    auto it = client_sockets.begin();
    while (it != client_sockets.end()) {
        int bytes_sent = send(*it, payload.c_str(), payload.length(), 0);
        if (bytes_sent == -1) {
            std::cout << "[Server] Client disconnected." << std::endl;
            close(*it);
            it = client_sockets.erase(it);
        } else {
            ++it;
        }
    }
}

void TcpServer::stop() {
    running = false;
    close(server_fd);
    if (listener_thread.joinable()) {
        listener_thread.join();
    }
    
    std::lock_guard<std::mutex> lock(clients_mutex);
    for (int sock : client_sockets) {
        close(sock);
    }
    client_sockets.clear();
}
