#include "patterns/Strategy.hpp"
#include "Elevator.hpp"
#include <cmath>
#include <limits>

int NearestStrategy::selectElevator(const std::vector<Elevator*>& elevators, int floor) {
    int bestIdx = -1;
    int minDistance = std::numeric_limits<int>::max();

    for (size_t i = 0; i < elevators.size(); ++i) {
        int dist = std::abs(elevators[i]->getCurrentFloor() - floor);
        if (dist < minDistance) {
            minDistance = dist;
            bestIdx = static_cast<int>(i);
        }
    }
    return bestIdx;
}

int LeastLoadedStrategy::selectElevator(const std::vector<Elevator*>& elevators, int /*floor*/) {
    int bestIdx = -1;
    int minQueue = std::numeric_limits<int>::max();

    for (size_t i = 0; i < elevators.size(); ++i) {
        int qsize = elevators[i]->getQueueSize();
        if (qsize < minQueue) {
            minQueue = qsize;
            bestIdx = static_cast<int>(i);
        }
    }
    return bestIdx;
}