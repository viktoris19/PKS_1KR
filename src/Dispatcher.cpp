#include "Dispatcher.hpp"
#include "patterns/Strategy.hpp"

Dispatcher::Dispatcher() : strategy(nullptr) {}

void Dispatcher::setStrategy(std::unique_ptr<DispatchStrategy> newStrategy) {
    strategy = std::move(newStrategy);
}

Elevator* Dispatcher::selectElevator(int floor) {
    if (elevators.empty() || !strategy) return nullptr;

    int idx = strategy->selectElevator(elevators, floor);
    if (idx >= 0 && idx < static_cast<int>(elevators.size())) {
        return elevators[idx];
    }
    return nullptr;
}