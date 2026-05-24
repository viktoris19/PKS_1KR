#include "Building.hpp"
#include "Logger.hpp"
#include "patterns/Strategy.hpp"
#include <iostream>
#include <iomanip>

Building::Building() : floors(10), elevatorCount(2) {}

Building::~Building() {
    for (auto e : elevators) delete e;
}

void Building::configure(int f, int e, int speed, int openTime, int closeTime) {
    floors = f;
    elevatorCount = e;

    for (auto el : elevators) delete el;
    elevators.clear();

    for (int i = 0; i < elevatorCount; i++) {
        elevators.push_back(new Elevator(i + 1, speed, openTime, closeTime));
    }

    dispatcher.setElevators(elevators);

    Logger::getInstance().log("Здание настроено: " + std::to_string(floors) + " этажей, " + std::to_string(elevatorCount) + " лифтов");

    std::cout << "\n=== НАСТРОЙКИ СОХРАНЕНЫ ===\n";
    std::cout << "Этажей: " << floors << "\n";
    std::cout << "Лифтов: " << elevatorCount << "\n";
    std::cout << "Скорость: " << speed << " мс/этаж\n";
    std::cout << "Время открытия: " << openTime << " мс\n";
    std::cout << "Время закрытия: " << closeTime << " мс\n";
}

void Building::externalCall(int floor) {
    if (floor < 1 || floor > floors) {
        std::cout << "Ошибка: этаж от 1 до " << floors << "\n";
        return;
    }

    Elevator* best = dispatcher.selectElevator(floor);
    if (best) {
        best->addExternalRequest(floor);
        std::cout << "Лифт " << best->getId() << " назначен на этаж " << floor << "\n";
        notify("Вызов лифта на этаж " + std::to_string(floor));
    }
}

void Building::internalCall(int elevatorIdx, int floor) {
    if (elevatorIdx < 1 || elevatorIdx > elevatorCount) {
        std::cout << "Ошибка: лифт от 1 до " << elevatorCount << "\n";
        return;
    }
    if (floor < 1 || floor > floors) {
        std::cout << "Ошибка: этаж от 1 до " << floors << "\n";
        return;
    }
    elevators[elevatorIdx - 1]->addInternalRequest(floor);
    std::cout << "Лифт " << elevatorIdx << ": добавлен этаж " << floor << " в очередь\n";
    notify("Внутренний вызов в лифте " + std::to_string(elevatorIdx) + " на этаж " + std::to_string(floor));
}

void Building::closeDoors(int elevatorIdx) {
    if (elevatorIdx < 1 || elevatorIdx > elevatorCount) {
        std::cout << "Ошибка: лифт от 1 до " << elevatorCount << "\n";
        return;
    }
    elevators[elevatorIdx - 1]->manualCloseDoors();
    std::cout << "Двери лифта " << elevatorIdx << " закрываются.\n";
    notify("Лифт " + std::to_string(elevatorIdx) + ": закрытие дверей");
}

void Building::holdDoors(int elevatorIdx) {
    if (elevatorIdx < 1 || elevatorIdx > elevatorCount) {
        std::cout << "Ошибка: лифт от 1 до " << elevatorCount << "\n";
        return;
    }
    elevators[elevatorIdx - 1]->holdDoors();
    std::cout << "Двери лифта " << elevatorIdx << " удерживаются.\n";
    notify("Лифт " + std::to_string(elevatorIdx) + ": удержание дверей");
}

void Building::showStatus() const {
    std::cout << "\n=== СТАТУС ЛИФТОВ ===\n";
    for (auto e : elevators) {
        std::cout << e->getStatus() << "\n";
    }
    std::cout << "======================\n";
}

void Building::reset() {
    configure(floors, elevatorCount, 200, 1000, 1000);
    std::cout << "Симуляция сброшена.\n";
    notify("Сброс симуляции");
}