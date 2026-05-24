#include "Logger.hpp"
#include <iostream>
#include <fstream>
#include <chrono>
#include <iomanip>
#include <ctime>

// Implementation is mostly in header, but we need to define the destructor
// to ensure proper cleanup

Logger::~Logger() {
    if (logFile.is_open()) {
        logFile.close();
    }
}

void Logger::log(const std::string& message) {
    if (!enabled) return;

    auto now = std::chrono::system_clock::now();
    auto time = std::chrono::system_clock::to_time_t(now);

    if (logFile.is_open()) {
        logFile << std::put_time(std::localtime(&time), "%Y-%m-%d %H:%M:%S") << " - " << message << std::endl;
        logFile.flush();
    }

    std::cout << "[LOG] " << message << std::endl;
}