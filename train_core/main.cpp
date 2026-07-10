#include <iostream>
#include <vector>
#include <thread>
#include <chrono>
#include <mutex>
#include "Train.h"
#include "TcpServer.h"

int main() {
    std::cout << "Starting Hitachi Distributed Train Supervision Engine..." << std::endl;

    // Initialize Trains
    std::vector<Train> network;
    network.emplace_back("TRN-101", "Red Line");
    network.emplace_back("TRN-102", "Blue Line");
    network.emplace_back("TRN-103", "Green Line");

    network[0].setSpeed(25.0); // 25 m/s
    network[1].setSpeed(18.0);
    network[2].setSpeed(22.0);

    // Initialize TCP Server for telemetry streaming
    TcpServer server(8080);
    server.start();

    // Simulation Loop (runs on main thread)
    std::mutex data_mutex;
    
    auto last_time = std::chrono::steady_clock::now();

    while (true) {
        auto current_time = std::chrono::steady_clock::now();
        std::chrono::duration<double> diff = current_time - last_time;
        last_time = current_time;
        double dt = diff.count();

        std::string jsonPayload = "[";
        {
            std::lock_guard<std::mutex> lock(data_mutex);
            for (size_t i = 0; i < network.size(); ++i) {
                network[i].update(dt);
                jsonPayload += network[i].toJSON();
                if (i < network.size() - 1) jsonPayload += ",";
            }
        }
        jsonPayload += "]";

        // Broadcast telemetry to any connected clients
        server.broadcast(jsonPayload);

        // Run simulation at ~10Hz
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    return 0;
}
