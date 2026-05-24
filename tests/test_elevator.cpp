#include <gtest/gtest.h>
#include <thread>
#include <chrono>
#include "Elevator.hpp"

using namespace std::chrono_literals;

bool waitForFloor(Elevator& e, int targetFloor, int timeoutMs = 1000) {
    auto start = std::chrono::steady_clock::now();
    while (std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::steady_clock::now() - start).count() < timeoutMs) {
        if (e.getCurrentFloor() == targetFloor) return true;
        std::this_thread::sleep_for(10ms);
    }
    return false;
}

bool waitForState(Elevator& e, const std::string& stateSubstr, int timeoutMs = 1000) {
    auto start = std::chrono::steady_clock::now();
    while (std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::steady_clock::now() - start).count() < timeoutMs) {
        if (e.getStatus().find(stateSubstr) != std::string::npos) return true;
        std::this_thread::sleep_for(10ms);
    }
    return false;
}

// ----------------------------------------------------------------------
// 1. Конструктор
// ----------------------------------------------------------------------
TEST(ElevatorTest, ConstructorInitialState) {
Elevator e(1);
std::this_thread::sleep_for(20ms);
EXPECT_EQ(e.getCurrentFloor(), 1);
EXPECT_EQ(e.getQueueSize(), 0);
EXPECT_TRUE(waitForState(e, "Idle"));
}

TEST(ElevatorTest, ConstructorSetsIdCorrectly) {
Elevator e(42);
EXPECT_EQ(e.getId(), 42);
}

TEST(ElevatorTest, ConstructorDefaultsToFirstFloor) {
Elevator e(5);
EXPECT_EQ(e.getCurrentFloor(), 1);
}

// ----------------------------------------------------------------------
// 2. Внешние вызовы
// ----------------------------------------------------------------------
TEST(ElevatorTest, AddExternalRequestTriggersMovement) {
Elevator e(1, 50, 10, 10);   // скорость 50 мс/этаж, двери 10 мс
e.addExternalRequest(5);
EXPECT_TRUE(waitForFloor(e, 5, 1000));
EXPECT_EQ(e.getCurrentFloor(), 5);
}

TEST(ElevatorTest, AddExternalRequestSameFloor) {
Elevator e(1, 50, 10, 10);
e.setCurrentFloorForTest(5);
e.addExternalRequest(5);
std::this_thread::sleep_for(50ms);
EXPECT_EQ(e.getCurrentFloor(), 5);
EXPECT_EQ(e.getQueueSize(), 0);
}

TEST(ElevatorTest, AddExternalRequestWhileMoving) {
Elevator e(1, 50, 10, 10);
e.addExternalRequest(5);
std::this_thread::sleep_for(100ms);
e.addExternalRequest(3);
EXPECT_TRUE(waitForFloor(e, 5, 1000));
EXPECT_TRUE(waitForFloor(e, 3, 1000));
EXPECT_EQ(e.getCurrentFloor(), 3);
}

TEST(ElevatorTest, MultipleExternalRequestsAreQueued) {
Elevator e(1, 50, 10, 10);
e.addExternalRequest(3);
e.addExternalRequest(7);
EXPECT_TRUE(waitForFloor(e, 3, 1000));
EXPECT_TRUE(waitForFloor(e, 7, 1000));
EXPECT_EQ(e.getCurrentFloor(), 7);
}

// ----------------------------------------------------------------------
// 3. Внутренние вызовы
// ----------------------------------------------------------------------
TEST(ElevatorTest, AddInternalRequestPushesToQueue) {
Elevator e(1);
e.addInternalRequest(3);
e.addInternalRequest(7);
EXPECT_EQ(e.getQueueSize(), 2);
}

TEST(ElevatorTest, AddInternalRequestSameFloor) {
Elevator e(1, 50, 50, 50);
e.setCurrentFloorForTest(1);
e.addInternalRequest(1);
// Запрос на текущем этаже – лифт открывает двери и удаляет запрос
EXPECT_TRUE(waitForState(e, "DoorOpen", 500));
EXPECT_EQ(e.getQueueSize(), 0);
}

TEST(ElevatorTest, InternalRequestsProcessedInOrder) {
Elevator e(1, 50, 10, 10);
e.addInternalRequest(3);
e.addInternalRequest(1);
EXPECT_TRUE(waitForFloor(e, 3, 1000));
EXPECT_TRUE(waitForFloor(e, 1, 1000));
EXPECT_EQ(e.getCurrentFloor(), 1);
}

TEST(ElevatorTest, AddInternalRequestDuringDoorOpen) {
Elevator e(1, 50, 100, 100);
e.addExternalRequest(2);
EXPECT_TRUE(waitForFloor(e, 2, 1000));
e.addInternalRequest(1);
EXPECT_TRUE(waitForFloor(e, 1, 1000));
EXPECT_EQ(e.getCurrentFloor(), 1);
}

// ----------------------------------------------------------------------
// 4. Движение
// ----------------------------------------------------------------------
TEST(ElevatorTest, SingleMoveExternal) {
Elevator e(1, 50, 10, 10);
e.addExternalRequest(3);
EXPECT_TRUE(waitForFloor(e, 3, 1000));
EXPECT_EQ(e.getCurrentFloor(), 3);
}

TEST(ElevatorTest, MoveWithMultipleRequests) {
Elevator e(1, 50, 10, 10);
e.addExternalRequest(4);
EXPECT_TRUE(waitForFloor(e, 4, 1000));
e.addInternalRequest(2);
EXPECT_TRUE(waitForFloor(e, 2, 1000));
EXPECT_EQ(e.getCurrentFloor(), 2);
}

TEST(ElevatorTest, MoveUpAndDownSequentially) {
Elevator e(1, 50, 10, 10);
e.addExternalRequest(5);
EXPECT_TRUE(waitForFloor(e, 5, 1000));
e.addInternalRequest(2);
EXPECT_TRUE(waitForFloor(e, 2, 1000));
e.addInternalRequest(7);
EXPECT_TRUE(waitForFloor(e, 7, 1000));
EXPECT_EQ(e.getCurrentFloor(), 7);
}

// ----------------------------------------------------------------------
// 5. Двери и состояния
// ----------------------------------------------------------------------
TEST(ElevatorTest, DoorsOpenAfterArrival) {
Elevator e(1, 50, 100, 100);
e.addExternalRequest(2);
EXPECT_TRUE(waitForFloor(e, 2, 1000));
EXPECT_TRUE(waitForState(e, "DoorOpen", 500));
}

TEST(ElevatorTest, HoldDoorsDoesNotChangeState) {
Elevator e(1, 50, 500, 500);
e.addExternalRequest(3);
EXPECT_TRUE(waitForFloor(e, 3, 1000));
e.holdDoors();
std::this_thread::sleep_for(100ms);
EXPECT_NE(e.getStatus().find("DoorOpen"), std::string::npos);
}
