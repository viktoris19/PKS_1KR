#ifndef DISPATCHER_HPP
#define DISPATCHER_HPP

#include <vector>
#include <memory>
#include "Elevator.hpp"
#include "patterns/Strategy.hpp"

class Dispatcher {
private:
    std::vector<Elevator*> elevators;
    std::unique_ptr<DispatchStrategy> strategy;

public:
    Dispatcher();
    ~Dispatcher() = default;

    void setElevators(const std::vector<Elevator*>& elevs) { elevators = elevs; }
    void setStrategy(std::unique_ptr<DispatchStrategy> newStrategy);
    Elevator* selectElevator(int floor);
    int getElevatorCount() const { return elevators.size(); }
};

#endif