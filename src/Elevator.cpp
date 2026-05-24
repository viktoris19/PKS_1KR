#include "Elevator.hpp"
#include "Logger.hpp"
#include "patterns/State.hpp"
#include <iostream>
#include <chrono>
#include <thread>
#include <memory>

using namespace std::chrono_literals;

void IdleState::onEntry(Elevator* elevator) {
    std::cout << "Лифт " << elevator->getId() << " в режиме ожидания\n";
}

void IdleState::onExit(Elevator* elevator) {}

void IdleState::handleRequest(Elevator* elevator) {
    if (elevator->hasRequests()) {
        elevator->setState(new MovingState());
    }
}

void MovingState::onEntry(Elevator* elevator) {
    std::cout << "Лифт " << elevator->getId() << " начинает движение\n";
    elevator->startMoving();
}

void MovingState::onExit(Elevator* elevator) {}

void MovingState::handleRequest(Elevator* elevator) {
}

void DoorOpenState::onEntry(Elevator* elevator) {
    elevator->openDoors();
}

void DoorOpenState::onExit(Elevator* elevator) {
    elevator->closeDoors();
}

void DoorOpenState::handleRequest(Elevator* elevator) {
    if (elevator->hasRequests()) {
        elevator->setState(new MovingState());
    } else {
        elevator->setState(new IdleState());
    }
}

Elevator::~Elevator() {
    isRunning = false;
    cv.notify_all();
    if (workerThread.joinable()) workerThread.join();
    delete currentState;
    Logger::getInstance().log("Лифт " + std::to_string(id) + " уничтожен");
}

Elevator::Elevator(int id, int speedMs, int openTime, int closeTime, int idleTimeout)
        : id(id), currentFloor(1), hasExternalRequest(false), targetFloor(1),
          speedMsPerFloor(speedMs), doorOpenTimeMs(openTime), doorCloseTimeMs(closeTime),
          idleTimeoutMs(idleTimeout), isRunning(true), totalTrips(0), totalDistance(0),
          currentState(nullptr), testMode(false)
{
    setState(new IdleState());
    if (!testMode) {
        workerThread = std::thread(&Elevator::run, this);
    }
    Logger::getInstance().log("Лифт " + std::to_string(id) + " создан");
}

void Elevator::setState(ElevatorState* newState) {
    if (currentState) currentState->onExit(this);
    currentState = newState;
    if (currentState) currentState->onEntry(this);
}

bool Elevator::hasRequests() const {
    std::lock_guard<std::mutex> lock(const_cast<std::mutex&>(mtx));
    return hasExternalRequest || !internalRequests.empty();
}

int Elevator::getNextTarget() const {
    std::lock_guard<std::mutex> lock(const_cast<std::mutex&>(mtx));
    if (hasExternalRequest) return targetFloor;
    if (!internalRequests.empty()) return internalRequests.front();
    return currentFloor;
}

void Elevator::startMoving() {
    int target = getNextTarget();
    {
        std::lock_guard<std::mutex> lock(mtx);
        if (hasExternalRequest && target == targetFloor) {
            hasExternalRequest = false;
        } else if (!internalRequests.empty() && target == internalRequests.front()) {
            internalRequests.pop();
        }
    }
    moveToFloor(target);
    setState(new DoorOpenState());
}

void Elevator::openDoors() {
    std::this_thread::sleep_for(std::chrono::milliseconds(doorOpenTimeMs / 2));
    std::this_thread::sleep_for(std::chrono::milliseconds(doorOpenTimeMs / 2));
    std::cout << "Лифт " << id << ": Двери открыты. Заходите.\n";
    std::this_thread::sleep_for(std::chrono::milliseconds(doorOpenTimeMs));
}

void Elevator::closeDoors() {
    std::this_thread::sleep_for(std::chrono::milliseconds(doorCloseTimeMs / 2));
    std::this_thread::sleep_for(std::chrono::milliseconds(doorCloseTimeMs / 2));
}

void Elevator::addExternalRequest(int floor) {
    std::lock_guard<std::mutex> lock(mtx);
    hasExternalRequest = true;
    targetFloor = floor;
    cv.notify_one();
    Logger::getInstance().log("Лифт " + std::to_string(id) + ": внешний вызов на этаж " + std::to_string(floor));
}

void Elevator::addInternalRequest(int floor) {
    std::lock_guard<std::mutex> lock(mtx);
    internalRequests.push(floor);
    cv.notify_one();
    Logger::getInstance().log("Лифт " + std::to_string(id) + ": внутренний вызов на этаж " + std::to_string(floor));
}

void Elevator::manualCloseDoors() {
    std::lock_guard<std::mutex> lock(mtx);
    if (currentState && currentState->getName() == "DoorOpen") {
        if (hasRequests())
            setState(new MovingState());
        else
            setState(new IdleState());
    }
}

void Elevator::holdDoors() {
    std::lock_guard<std::mutex> lock(mtx);
    if (currentState && currentState->getName() == "DoorOpen") {
        Logger::getInstance().log("Лифт " + std::to_string(id) + ": двери удерживаются");
    }
}

std::string Elevator::getStatus() const {
    std::lock_guard<std::mutex> lock(const_cast<std::mutex&>(mtx));
    std::string stateName = currentState ? currentState->getName() : "UNKNOWN";
    char buffer[100];
    snprintf(buffer, sizeof(buffer), "Лифт %2d | %d | %s", id, currentFloor, stateName.c_str());
    return std::string(buffer);
}

int Elevator::getQueueSize() const {
    std::lock_guard<std::mutex> lock(const_cast<std::mutex&>(mtx));
    return internalRequests.size() + (hasExternalRequest ? 1 : 0);
}

void Elevator::run() {
    while (isRunning) {
        std::unique_lock<std::mutex> lock(mtx);
        cv.wait(lock, [this] { return hasExternalRequest || !internalRequests.empty() || !isRunning; });
        if (!isRunning) break;

        lock.unlock();
        if (currentState) {
            currentState->handleRequest(this);
        }
        std::this_thread::sleep_for(50ms);
    }
}

void Elevator::moveToFloor(int target) {
    if (currentFloor == target) return;

    while (currentFloor != target) {
        std::this_thread::sleep_for(std::chrono::milliseconds(speedMsPerFloor));
        if (target > currentFloor)
            currentFloor++;
        else
            currentFloor--;
        std::this_thread::sleep_for(10ms);
    }

    totalTrips++;
    totalDistance += std::abs(currentFloor - target);
    Logger::getInstance().log("Лифт " + std::to_string(id) + " прибыл на этаж " + std::to_string(currentFloor));
}