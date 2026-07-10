#ifndef TRAIN_H
#define TRAIN_H

#include <string>

class Train {
private:
    std::string id;
    double position; // Position on the track in meters
    double speed;    // Speed in m/s
    std::string line;
    std::string status;

public:
    Train(std::string id, std::string line);
    
    // Updates train physics
    void update(double dt);
    
    // Setters & Getters
    void setSpeed(double newSpeed);
    std::string toJSON() const;
    std::string getId() const;
};

#endif // TRAIN_H
