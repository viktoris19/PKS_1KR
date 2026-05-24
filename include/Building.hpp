#ifndef BUILDING_HPP
#define BUILDING_HPP

#include <vector>
#include <memory>
#include "Elevator.hpp"
#include "Dispatcher.hpp"
#include "patterns/Observer.hpp"

class Building : public Subject {
private:
    int floors;
    int elevatorCount;
    std::vector<Elevator*> elevators;
    Dispatcher dispatcher;

public:
    Building();
    ~Building();

    void configure(int f, int e, int speed, int openTime, int closeTime);
    void externalCall(int floor);
    void internalCall(int elevatorIdx, int floor);
    void closeDoors(int elevatorIdx);
    void holdDoors(int elevatorIdx);
    void showStatus() const;
    void reset();

    int getFloors() const { return floors; }
    int getElevatorCount() const { return elevatorCount; }
    Dispatcher& getDispatcher() { return dispatcher; }
};

#endif