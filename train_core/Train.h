#ifndef TRAIN_H
#define TRAIN_H

#include <string>

class Train {
private:
    std::string id;
    double position; // Position on the track in meters
    double speed;    // Speed in m/s
    double acceleration; // Current acceleration in m/s^2
    std::string line;
    std::string status;
    
    // Physics limits
    const double MAX_SPEED = 30.0;
    const double MAX_ACCEL = 1.0;
    const double MAX_BRAKE = -1.5;

public:
    Train(std::string id, std::string line);
    
    // Updates train physics (kinematics)
    void update(double dt);
    
    // Control interface
    void commandSpeed(double targetSpeed);
    void applyEmergencyBrake();
    void cruise();

    // Getters
    double getPosition() const;
    double getSpeed() const;
    std::string getId() const;
    std::string getLine() const;
    std::string getStatus() const;
    
    std::string toJSON() const;
    
    // Custom Memory Allocator Overrides
    static void* operator new(size_t size);
    static void operator delete(void* pointer);
};

#endif // TRAIN_H
