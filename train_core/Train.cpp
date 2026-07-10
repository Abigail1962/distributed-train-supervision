#include "Train.h"
#include <sstream>

Train::Train(std::string id, std::string line) : id(id), line(line), position(0.0), speed(0.0), status("IDLE") {}

void Train::update(double dt) {
    if (status == "RUNNING") {
        position += speed * dt;
        if (position > 10000.0) { // Reset after 10km for simulation
            position = 0.0;
        }
    }
}

void Train::setSpeed(double newSpeed) {
    speed = newSpeed;
    if (speed > 0) {
        status = "RUNNING";
    } else {
        status = "STOPPED";
    }
}

std::string Train::getId() const {
    return id;
}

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
