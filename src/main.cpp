#include <iostream>
#include <string>
#include <sstream>
#include <limits>
#include <memory>
#include "Building.hpp"
#include "ConsoleView.hpp"
#include "Logger.hpp"
#include "patterns/Strategy.hpp"
#include "patterns/Command.hpp"

using namespace std;

void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

bool authenticate() {
    string username, password;
    cout << "\n=== АВТОРИЗАЦИЯ ДИСПЕТЧЕРА ===\n";
    cout << "Логин: ";
    cin >> username;
    cout << "Пароль: ";
    cin >> password;
    clearInput();
    return (username == "admin" && password == "1234");
}

class CallCommand : public Command {
    Building& building;
    int floor;
public:
    CallCommand(Building& b, int f) : building(b), floor(f) {}
    void execute() override { building.externalCall(floor); }
    std::string getName() const override { return "call"; }
};

class InsideCommand : public Command {
    Building& building;
    int elevatorIdx;
    int floor;
public:
    InsideCommand(Building& b, int e, int f) : building(b), elevatorIdx(e), floor(f) {}
    void execute() override { building.internalCall(elevatorIdx, floor); }
    std::string getName() const override { return "inside"; }
};

class CloseCommand : public Command {
    Building& building;
    int elevatorIdx;
public:
    CloseCommand(Building& b, int e) : building(b), elevatorIdx(e) {}
    void execute() override { building.closeDoors(elevatorIdx); }
    std::string getName() const override { return "close"; }
};

class HoldCommand : public Command {
    Building& building;
    int elevatorIdx;
public:
    HoldCommand(Building& b, int e) : building(b), elevatorIdx(e) {}
    void execute() override { building.holdDoors(elevatorIdx); }
    std::string getName() const override { return "hold"; }
};

class StatusCommand : public Command {
    Building& building;
public:
    StatusCommand(Building& b) : building(b) {}
    void execute() override { building.showStatus(); }
    std::string getName() const override { return "status"; }
};

void userMenu(Building& building) {
    std::string line;
    CommandInvoker invoker;

    while (true) {
        building.showStatus();
        std::cout << "\n=== ДОСТУПНЫЕ КОМАНДЫ ===\n";
        std::cout << "  call   <этаж>        - Вызвать лифт\n";
        std::cout << "  inside <лифт> <этаж> - Выбрать этаж в лифте\n";
        std::cout << "  close  <лифт>        - Закрыть двери\n";
        std::cout << "  hold   <лифт>        - Удерживать двери\n";
        std::cout << "  status               - Статус\n";
        std::cout << "  exit                 - Выход\n";
        std::cout << "\n> ";

        std::getline(std::cin, line);
        if (line.empty()) continue;

        std::istringstream iss(line);
        std::string cmdName;
        iss >> cmdName;

        if (cmdName == "call") {
            int floor;
            if (iss >> floor) {
                auto cmd = std::make_unique<CallCommand>(building, floor);
                invoker.executeCommand(std::move(cmd));
            } else {
                std::cout << "Ошибка: укажите этаж.\n";
            }
        }
        else if (cmdName == "inside") {
            int elevator, floor;
            if (iss >> elevator >> floor) {
                auto cmd = std::make_unique<InsideCommand>(building, elevator, floor);
                invoker.executeCommand(std::move(cmd));
            } else {
                std::cout << "Ошибка: укажите лифт и этаж.\n";
            }
        }
        else if (cmdName == "close") {
            int elevator;
            if (iss >> elevator) {
                auto cmd = std::make_unique<CloseCommand>(building, elevator);
                invoker.executeCommand(std::move(cmd));
            } else {
                std::cout << "Ошибка: укажите номер лифта.\n";
            }
        }
        else if (cmdName == "hold") {
            int elevator;
            if (iss >> elevator) {
                auto cmd = std::make_unique<HoldCommand>(building, elevator);
                invoker.executeCommand(std::move(cmd));
            } else {
                std::cout << "Ошибка: укажите номер лифта.\n";
            }
        }
        else if (cmdName == "status") {
            auto cmd = std::make_unique<StatusCommand>(building);
            invoker.executeCommand(std::move(cmd));
        }
        else if (cmdName == "exit") {
            break;
        }
        else {
            std::cout << "Неизвестная команда. Доступны: call, inside, close, hold, status, exit\n";
        }
    }
}

void dispatcherMenu(Building& building) {
    string line;
    while (true) {
        cout << "\n=== МЕНЮ ДИСПЕТЧЕРА ===\n";
        cout << "  config          - Настройка здания\n";
        cout << "  algorithm       - Выбор алгоритма диспетчеризации\n";
        cout << "  reset           - Сброс симуляции\n";
        cout << "  status          - Статус лифтов\n";
        cout << "  exit            - Выход\n";
        cout << "\n> ";

        getline(cin, line);
        if (line.empty()) continue;

        istringstream iss(line);
        string command;
        iss >> command;

        if (command == "config") {
            int floors, elevators, speed, openTime, closeTime;
            cout << "Этажи (1-50): "; cin >> floors;
            if (cin.fail()) { clearInput(); cout << "Ошибка.\n"; continue; }
            cout << "Лифты (1-10): "; cin >> elevators;
            if (cin.fail()) { clearInput(); cout << "Ошибка.\n"; continue; }
            cout << "Скорость (мс/этаж): "; cin >> speed;
            if (cin.fail()) { clearInput(); cout << "Ошибка.\n"; continue; }
            cout << "Время открытия (мс): "; cin >> openTime;
            if (cin.fail()) { clearInput(); cout << "Ошибка.\n"; continue; }
            cout << "Время закрытия (мс): "; cin >> closeTime;
            if (cin.fail()) { clearInput(); cout << "Ошибка.\n"; continue; }
            clearInput();
            building.configure(floors, elevators, speed, openTime, closeTime);
        }
        else if (command == "algorithm") {
            int algo;
            cout << "1 - Ближайший\n2 - Наименее загруженный\nВыбор: ";
            cin >> algo;
            if (cin.fail()) { clearInput(); cout << "Ошибка.\n"; continue; }
            clearInput();
            if (algo == 1) {
                building.getDispatcher().setStrategy(make_unique<NearestStrategy>());
                cout << "Выбран алгоритм: Ближайший\n";
            } else if (algo == 2) {
                building.getDispatcher().setStrategy(make_unique<LeastLoadedStrategy>());
                cout << "Выбран алгоритм: Наименее загруженный\n";
            } else {
                cout << "Неверный выбор.\n";
            }
        }
        else if (command == "reset") {
            building.reset();
            clearInput();
        }
        else if (command == "status") {
            building.showStatus();
        }
        else if (command == "exit") {
            break;
        }
        else {
            cout << "Неизвестная команда.\n";
        }
    }
}

int main() {
    Building building;

    cout << "\n========================================\n";
    cout << "     ПЕРВИЧНАЯ НАСТРОЙКА СИМУЛЯТОРА\n";
    cout << "========================================\n";

    int floors, elevators, speed, openTime, closeTime;
    cout << "Введите количество этажей (1-50): "; cin >> floors;
    if (cin.fail()) { clearInput(); floors = 10; }
    cout << "Введите количество лифтов (1-10): "; cin >> elevators;
    if (cin.fail()) { clearInput(); elevators = 2; }
    cout << "Введите скорость лифта (мс/этаж): "; cin >> speed;
    if (cin.fail()) { clearInput(); speed = 200; }
    cout << "Введите время открытия дверей (мс): "; cin >> openTime;
    if (cin.fail()) { clearInput(); openTime = 1000; }
    cout << "Введите время закрытия дверей (мс): "; cin >> closeTime;
    if (cin.fail()) { clearInput(); closeTime = 1000; }
    clearInput();

    building.configure(floors, elevators, speed, openTime, closeTime);
    building.getDispatcher().setStrategy(make_unique<NearestStrategy>());

    ConsoleView view(&building);
    building.attach(&view);

    int choice;
    while (true) {
        cout << "\n========================================\n";
        cout << "     СИМУЛЯТОР РАБОТЫ ЛИФТОВ\n";
        cout << "========================================\n";
        cout << "1. Пользователь\n";
        cout << "2. Диспетчер (требуется авторизация)\n";
        cout << "3. Выход\n";
        cout << "Выберите: ";
        cin >> choice;
        if (cin.fail()) {
            clearInput();
            cout << "Ошибка ввода.\n";
            continue;
        }
        clearInput();

        if (choice == 1) {
            userMenu(building);
        }
        else if (choice == 2) {
            if (authenticate()) {
                dispatcherMenu(building);
            } else {
                cout << "Неверный логин или пароль! Доступ запрещён.\n";
            }
        }
        else if (choice == 3) {
            cout << "До свидания!\n";
            break;
        }
        else {
            cout << "Неверный выбор. Попробуйте снова.\n";
        }
    }
    return 0;
}