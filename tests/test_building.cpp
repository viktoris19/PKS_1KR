#include <gtest/gtest.h>
#include "Building.hpp"

TEST(BuildingTest, ConfigureCreatesElevators) {
Building b;
b.configure(10, 2, 100, 100, 100);
EXPECT_EQ(b.getFloors(), 10);
EXPECT_EQ(b.getElevatorCount(), 2);
}

TEST(BuildingTest, ExternalCallDoesNotCrash) {
Building b;
b.configure(5, 1, 50, 50, 50);
b.externalCall(3);
SUCCEED();
}

TEST(BuildingTest, InternalCallWithinRange) {
Building b;
b.configure(8, 2, 100, 100, 100);
b.internalCall(1, 4);
SUCCEED();
}

TEST(BuildingTest, ResetWorks) {
Building b;
b.configure(8, 2, 200, 300, 400);
b.reset();
EXPECT_EQ(b.getFloors(), 8);
EXPECT_EQ(b.getElevatorCount(), 2);
}

TEST(BuildingTest, CloseDoorsDoesNotCrash) {
Building b;
b.configure(5, 1, 50, 50, 50);
b.closeDoors(1);
SUCCEED();
}