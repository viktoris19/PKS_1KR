#include "ConsoleView.hpp"
#include <iostream>

void ConsoleView::displayMenu() {
    std::cout << "\n========================================\n";
    std::cout << "     СИМУЛЯТОР ЛИФТОВ\n";
    std::cout << "========================================\n";
}

void ConsoleView::displayElevatorStatus() {
    if (building) building->showStatus();
}