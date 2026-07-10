#include "Train.h"
#include "MemoryPool.h"
#include <sstream>
#include <algorithm>
#include <cmath>

// Define a static MemoryPool specifically for Train objects (Size: 100 trains)
static MemoryPool<Train, 100> trainPool;

void* Train::operator new(size_t size) {
    if (size != sizeof(Train)) {
        return ::operator new(size); // Fallback for unexpected sizes
    }
    return trainPool.allocate();
}

void Train::operator delete(void* pointer) {
    trainPool.deallocate(pointer);
}

Train::Train(std::string id, std::string line)  
    : id(id), line(line), position(0.0), speed(0.0), acceleration(0.0), status("STOPPED") {}

void Train::update(double dt) {
    // Kinematic updates
    speed += acceleration * dt;
    
    // Clamp speed limits
    if (speed < 0.0) {
        speed = 0.0;
        acceleration = 0.0; // Stop braking when stopped
        if (status == "BRAKING") status = "STOPPED";
    }
    if (speed > MAX_SPEED) {
        speed = MAX_SPEED;
        acceleration = 0.0;
        if (status == "ACCELERATING") status = "CRUISING";
    }
    
    position += speed * dt;
    
    if (position > 10000.0) { // Loop around
        position = 0.0;
    }
}

void Train::commandSpeed(double targetSpeed) {
    targetSpeed = std::min(targetSpeed, MAX_SPEED);
    if (speed < targetSpeed) {
        acceleration = MAX_ACCEL;
        status = "ACCELERATING";
    } else if (speed > targetSpeed) {
        acceleration = MAX_BRAKE;
        status = "BRAKING";
    } else {
        acceleration = 0.0;
        status = "CRUISING";
    }
}

void Train::applyEmergencyBrake() {
    acceleration = MAX_BRAKE * 2; // Harder braking
    status = "ATP_BRAKING";
}

void Train::cruise() {
    acceleration = 0.0;
    status = "CRUISING";
}

double Train::getPosition() const { return position; }
double Train::getSpeed() const { return speed; }
std::string Train::getId() const { return id; }
std::string Train::getLine() const { return line; }
std::string Train::getStatus() const { return status; }

std::string Train::toJSON() const {
    std::ostringstream oss;
    oss << "{"
        << "\"id\":\"" << id << "\","
        << "\"line\":\"" << line << "\","
        << "\"position\":" << position << ","
        << "\"speed\":" << speed << ","
        << "\"status\":\"" << status << "\""
        << "}";
    return oss.str();
}
