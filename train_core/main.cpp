#include <iostream>
#include <vector>
#include <thread>
#include <chrono>
#include <memory>
#include "Train.h"
#include "TcpServer.h"
#include "NetworkManager.h"
#include "Logger.h"
#include "ThreadPool.h"

int main() {
    LOG_INFO("Starting Hitachi Distributed Train Supervision Engine...");

    // Setup ThreadPool for handling simulation and network tasks
    ThreadPool pool(4); 

    NetworkManager network;
    
    // Spawn some trains using smart pointers wrapped around custom 'new'
    auto t1 = std::shared_ptr<Train>(new Train("TRN-101", "Red Line"));
    auto t2 = std::shared_ptr<Train>(new Train("TRN-102", "Red Line")); // Same line to test ATP
    auto t3 = std::shared_ptr<Train>(new Train("TRN-103", "Green Line"));

    // Put t2 ahead of t1 to test ATP intervention
    t1->update(0); // position 0
    
    // Hacky way to set position of t2 manually for ATP demo (normally encapsulated)
    // We will just let t2 start faster and get ahead, then slow it down
    t2->commandSpeed(25.0);
    t3->commandSpeed(22.0);

    network.addTrain(t1);
    network.addTrain(t2);
    network.addTrain(t3);

    // Initialize TCP Server for telemetry streaming
    TcpServer server(8080);
    server.start();

    // Start trains after a delay
    pool.enqueue([&]() {
        std::this_thread::sleep_for(std::chrono::seconds(2));
        t1->commandSpeed(30.0); // t1 goes fast
        LOG_INFO("TRN-101 departing at full speed.");
    });
    
    pool.enqueue([&]() {
        std::this_thread::sleep_for(std::chrono::seconds(5));
        t2->commandSpeed(5.0); // t2 slows down, t1 will catch up and trigger ATP!
        LOG_INFO("TRN-102 reducing speed, creating ATP hazard for TRN-101.");
    });

    // Simulation Loop (runs on main thread)
    auto last_time = std::chrono::steady_clock::now();

    while (true) {
        auto current_time = std::chrono::steady_clock::now();
        std::chrono::duration<double> diff = current_time - last_time;
        last_time = current_time;
        double dt = diff.count();

        // 1. Update Physics and ATP
        network.updateNetwork(dt);

        // 2. Extract Telemetry JSON
        std::string jsonPayload = network.getTelemetryJSON();

        // 3. Broadcast telemetry asynchronously using the ThreadPool
        pool.enqueue([&server, jsonPayload]() {
            server.broadcast(jsonPayload);
        });

        // Run simulation at ~10Hz
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    return 0;
}
