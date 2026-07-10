#include "NetworkManager.h"
#include "Logger.h"
#include <cmath>

NetworkManager::NetworkManager() {}

void NetworkManager::addTrain(std::shared_ptr<Train> train) {
    std::lock_guard<std::mutex> lock(net_mutex);
    trains.push_back(train);
    LOG_INFO("Added train " + train->getId() + " to network.");
}

void NetworkManager::enforceATP() {
    // Simplistic ATP: If a train on the same line is ahead by less than MIN_SAFE_DISTANCE, apply brakes.
    for (size_t i = 0; i < trains.size(); ++i) {
        for (size_t j = 0; j < trains.size(); ++j) {
            if (i == j) continue;
            
            auto& t1 = trains[i];
            auto& t2 = trains[j];
            
            if (t1->getLine() == t2->getLine()) {
                double dist = t2->getPosition() - t1->getPosition();
                // If t2 is ahead of t1, and distance is dangerously close
                if (dist > 0 && dist < MIN_SAFE_DISTANCE) {
                    if (t1->getStatus() != "ATP_BRAKING") {
                        LOG_WARN("ATP INTERVENTION: " + t1->getId() + " is approaching " + t2->getId() + " too closely. Applying brakes.");
                        t1->applyEmergencyBrake();
                    }
                } else if (dist > 0 && dist >= MIN_SAFE_DISTANCE && t1->getStatus() == "ATP_BRAKING") {
                    LOG_INFO("ATP CLEARED: " + t1->getId() + " safe distance restored. Resuming speed.");
                    t1->commandSpeed(20.0); // Resume speed
                }
            }
        }
    }
}

void NetworkManager::updateNetwork(double dt) {
    std::lock_guard<std::mutex> lock(net_mutex);
    enforceATP();
    
    for (auto& train : trains) {
        train->update(dt);
    }
}

std::string NetworkManager::getTelemetryJSON() {
    std::lock_guard<std::mutex> lock(net_mutex);
    std::string json = "[";
    for (size_t i = 0; i < trains.size(); ++i) {
        json += trains[i]->toJSON();
        if (i < trains.size() - 1) json += ",";
    }
    json += "]";
    return json;
}
