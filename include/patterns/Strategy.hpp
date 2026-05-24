#ifndef STRATEGY_HPP
#define STRATEGY_HPP

#include <vector>
#include <cmath>
#include <limits>

class Elevator;

class DispatchStrategy {
public:
    virtual ~DispatchStrategy() = default;
    virtual int selectElevator(const std::vector<Elevator*>& elevators, int floor) = 0;
};

class NearestStrategy : public DispatchStrategy {
public:
    int selectElevator(const std::vector<Elevator*>& elevators, int floor) override;
};

class LeastLoadedStrategy : public DispatchStrategy {
public:
    int selectElevator(const std::vector<Elevator*>& elevators, int floor) override;
};

#endif