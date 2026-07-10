#ifndef NETWORK_MANAGER_H
#define NETWORK_MANAGER_H

#include <vector>
#include <memory>
#include <mutex>
#include "Train.h"

class NetworkManager {
private:
    std::vector<std::shared_ptr<Train>> trains;
    std::mutex net_mutex;
    
    const double MIN_SAFE_DISTANCE = 300.0; // 300 meters

public:
    NetworkManager();
    
    void addTrain(std::shared_ptr<Train> train);
    void updateNetwork(double dt);
    
    // Automatic Train Protection (ATP)
    void enforceATP();
    
    std::string getTelemetryJSON();
};

#endif // NETWORK_MANAGER_H
