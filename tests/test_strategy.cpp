#include <gtest/gtest.h>
#include "patterns/Strategy.hpp"
#include "Elevator.hpp"

TEST(StrategyTest, NearestStrategySelectsClosest) {
std::vector<Elevator*> elevators;
Elevator* e1 = new Elevator(1);
Elevator* e2 = new Elevator(2);
e1->enableTestMode();
e2->enableTestMode();
e1->setCurrentFloorForTest(2);
e2->setCurrentFloorForTest(8);
elevators = {e1, e2};
NearestStrategy ns;
int idx = ns.selectElevator(elevators, 5);
EXPECT_EQ(idx, 0);
delete e1; delete e2;
}

TEST(StrategyTest, NearestStrategyReturnsMinusOneForEmptyList) {
std::vector<Elevator*> elevators;
NearestStrategy ns;
int idx = ns.selectElevator(elevators, 10);
EXPECT_EQ(idx, -1);
}

TEST(StrategyTest, LeastLoadedStrategySelectsMinQueue) {
std::vector<Elevator*> elevators;
Elevator* e1 = new Elevator(1);
Elevator* e2 = new Elevator(2);
e1->enableTestMode();
e2->enableTestMode();
e1->addInternalRequest(3);
e1->addInternalRequest(4);
e2->addInternalRequest(5);
elevators = {e1, e2};
LeastLoadedStrategy ls;
int idx = ls.selectElevator(elevators, 10);
EXPECT_EQ(idx, 1);
delete e1; delete e2;
}

TEST(StrategyTest, LeastLoadedStrategyTieBreaksByIndex) {
std::vector<Elevator*> elevators;
Elevator* e1 = new Elevator(1);
Elevator* e2 = new Elevator(2);
e1->enableTestMode();
e2->enableTestMode();
e1->addInternalRequest(3);
e2->addInternalRequest(5);
elevators = {e1, e2};
LeastLoadedStrategy ls;
int idx = ls.selectElevator(elevators, 10);
EXPECT_EQ(idx, 0);
delete e1; delete e2;
}