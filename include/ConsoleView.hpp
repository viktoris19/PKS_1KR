#ifndef CONSOLEVIEW_HPP
#define CONSOLEVIEW_HPP

#include "patterns/Observer.hpp"
#include "Building.hpp"
#include <iostream>

class ConsoleView : public Observer {
private:
    Building* building;

public:
    ConsoleView(Building* b) : building(b) {}

    void onNotify(const std::string& event) override {
        std::cout << "[СОБЫТИЕ] " << event << std::endl;
    }

    void displayMenu();
    void displayElevatorStatus();
};

#endif