#ifndef ELEVATOR_HPP
#define ELEVATOR_HPP

#include <queue>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <atomic>
#include <string>
#include "patterns/State.hpp"

class Elevator {
private:
    int id;
    int currentFloor;
    std::queue<int> internalRequests;
    bool hasExternalRequest;
    bool testMode;
    int targetFloor;

    int speedMsPerFloor;
    int doorOpenTimeMs;
    int doorCloseTimeMs;
    int idleTimeoutMs;

    std::atomic<bool> isRunning;
    std::thread workerThread;
    std::mutex mtx;
    std::condition_variable cv;

    int totalTrips;
    long long totalDistance;

    ElevatorState* currentState;

    void run();
    void moveToFloor(int target);
    void operateDoors(bool isExternal);

public:
    Elevator(int id, int speedMs = 200, int openTime = 1000, int closeTime = 1000, int idleTimeout = 5000);
    ~Elevator();

    void addExternalRequest(int floor);
    void addInternalRequest(int floor);
    void manualCloseDoors();
    void holdDoors();
    std::string getStatus() const;
    int getCurrentFloor() const { return currentFloor; }
    int getQueueSize() const;
    int getId() const { return id; }

    void setSpeed(int speed) { speedMsPerFloor = speed; }
    void setDoorTimes(int openTime, int closeTime) { doorOpenTimeMs = openTime; doorCloseTimeMs = closeTime; }

    void setCurrentFloorForTest(int floor) { currentFloor = floor; }

    void enableTestMode() { testMode = true; isRunning = false; }
    void setState(ElevatorState* newState);
    bool hasRequests() const;
    int getNextTarget() const;
    void startMoving();
    void openDoors();
    void closeDoors();
};
#endif