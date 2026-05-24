#ifndef LOGGER_HPP
#define LOGGER_HPP

#include <string>
#include <fstream>
#include <chrono>
#include <iomanip>
#include <iostream>
#include <ctime>
#include "patterns/Singleton.hpp"

class Logger : public Singleton<Logger> {
private:
    std::ofstream logFile;
    bool enabled;

public:
    Logger() : enabled(true) {
        logFile.open("elevator_simulator.log", std::ios::app);
    }

    ~Logger();

    void log(const std::string& message);

    void setEnabled(bool e) { enabled = e; }
};

#endif