#include <gtest/gtest.h>
#include "Dispatcher.hpp"
#include "Elevator.hpp"
#include "patterns/Strategy.hpp"

TEST(DispatcherTest, ConstructorCreatesNoElevators) {
Dispatcher d;
EXPECT_EQ(d.getElevatorCount(), 0);
}

TEST(DispatcherTest, SetElevatorsWorks) {
Dispatcher d;
std::vector<Elevator*> elevs;
elevs.push_back(new Elevator(1));
elevs.push_back(new Elevator(2));
d.setElevators(elevs);
EXPECT_EQ(d.getElevatorCount(), 2);
for (auto e : elevs) delete e;
}

TEST(DispatcherTest, SelectElevatorWithoutStrategyReturnsNull) {
Dispatcher d;
std::vector<Elevator*> elevs;
elevs.push_back(new Elevator(1));
d.setElevators(elevs);
Elevator* result = d.selectElevator(5);
EXPECT_EQ(result, nullptr);
delete elevs[0];
}

TEST(DispatcherTest, SelectElevatorWithNearestStrategy) {
Dispatcher d;
Elevator* e1 = new Elevator(1);
Elevator* e2 = new Elevator(2);
e1->setCurrentFloorForTest(2);
e2->setCurrentFloorForTest(7);
std::vector<Elevator*> elevs = {e1, e2};
d.setElevators(elevs);
d.setStrategy(std::make_unique<NearestStrategy>());
Elevator* selected = d.selectElevator(5);
EXPECT_EQ(selected, e2);
delete e1; delete e2;
}

TEST(DispatcherTest, SelectElevatorWithLeastLoadedStrategy) {
Dispatcher d;
Elevator* e1 = new Elevator(1);
Elevator* e2 = new Elevator(2);
e1->enableTestMode();
e2->enableTestMode();
e1->addInternalRequest(3);
e1->addInternalRequest(4);
e2->addInternalRequest(5);
std::vector<Elevator*> elevs = {e1, e2};
d.setElevators(elevs);
d.setStrategy(std::make_unique<LeastLoadedStrategy>());
Elevator* selected = d.selectElevator(10);
EXPECT_EQ(selected, e2);
delete e1; delete e2;
}

TEST(DispatcherTest, SelectElevatorReturnsNullWhenNoElevators) {
Dispatcher d;
d.setStrategy(std::make_unique<NearestStrategy>());
EXPECT_EQ(d.selectElevator(3), nullptr);
}