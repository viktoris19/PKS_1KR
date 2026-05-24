#ifndef STATE_HPP
#define STATE_HPP

#include <string>
#include <memory>

class Elevator;

class ElevatorState {
public:
    virtual ~ElevatorState() = default;
    virtual void onEntry(Elevator* elevator) = 0;
    virtual void onExit(Elevator* elevator) = 0;
    virtual void handleRequest(Elevator* elevator) = 0;
    virtual std::string getName() const = 0;
};

class IdleState : public ElevatorState {
public:
    void onEntry(Elevator* elevator) override;
    void onExit(Elevator* elevator) override;
    void handleRequest(Elevator* elevator) override;
    std::string getName() const override { return "Idle"; }
};

class MovingState : public ElevatorState {
public:
    void onEntry(Elevator* elevator) override;
    void onExit(Elevator* elevator) override;
    void handleRequest(Elevator* elevator) override;
    std::string getName() const override { return "Moving"; }
};

class DoorOpenState : public ElevatorState {
public:
    void onEntry(Elevator* elevator) override;
    void onExit(Elevator* elevator) override;
    void handleRequest(Elevator* elevator) override;
    std::string getName() const override { return "DoorOpen"; }
};

#endif