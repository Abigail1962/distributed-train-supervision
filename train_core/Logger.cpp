#include "Logger.h"
#include <iostream>
#include <chrono>
#include <iomanip>
#include <sstream>

Logger::Logger() : running(true) {
    outFile.open("engine.log", std::ios::app);
    worker = std::thread(&Logger::processEntries, this);
}

Logger::~Logger() {
    running = false;
    cv.notify_one();
    if (worker.joinable()) {
        worker.join();
    }
    if (outFile.is_open()) {
        outFile.close();
    }
}

Logger& Logger::getInstance() {
    static Logger instance;
    return instance;
}

void Logger::log(const std::string& level, const std::string& message) {
    auto now = std::chrono::system_clock::now();
    auto in_time_t = std::chrono::system_clock::to_time_t(now);
    
    std::stringstream ss;
    ss << std::put_time(std::localtime(&in_time_t), "%Y-%m-%d %X") << " [" << level << "] " << message;
    
    std::string formatted = ss.str();
    
    // Print to stdout immediately for visibility
    std::cout << formatted << std::endl;

    // Enqueue for async disk write
    {
        std::lock_guard<std::mutex> lock(mtx);
        logQueue.push(formatted);
    }
    cv.notify_one();
}

void Logger::processEntries() {
    while (running) {
        std::string message;
        {
            std::unique_lock<std::mutex> lock(mtx);
            cv.wait(lock, [this]() { return !logQueue.empty() || !running; });
            
            if (!logQueue.empty()) {
                message = logQueue.front();
                logQueue.pop();
            }
        }
        
        if (!message.empty() && outFile.is_open()) {
            outFile << message << std::endl;
        }
    }
}
