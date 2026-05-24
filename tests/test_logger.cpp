#include <gtest/gtest.h>
#include "Logger.hpp"
#include <fstream>

void clearLogFile() {
    std::ofstream ofs("elevator_simulator.log", std::ios::trunc);
    ofs.close();
}

TEST(LoggerTest, Singleton) {
Logger& a = Logger::getInstance();
Logger& b = Logger::getInstance();
EXPECT_EQ(&a, &b);
}

TEST(LoggerTest, LogDoesNotCrash) {
clearLogFile();
Logger::getInstance().log("Test message");
SUCCEED();
}

TEST(LoggerTest, LogWritesToFile) {
clearLogFile();
Logger::getInstance().log("HelloWorld");
std::ifstream f("elevator_simulator.log");
std::string line;
bool found = false;
while (std::getline(f, line)) {
if (line.find("HelloWorld") != std::string::npos) {
found = true;
break;
}
}
EXPECT_TRUE(found);
}

TEST(LoggerTest, LogContainsTimestamp) {
clearLogFile();
Logger::getInstance().log("TimestampTest");
std::ifstream f("elevator_simulator.log");
std::string line;
std::getline(f, line);
EXPECT_NE(line.find("20"), std::string::npos);
}

TEST(LoggerTest, DisableLogging) {
clearLogFile();
Logger::getInstance().setEnabled(false);
Logger::getInstance().log("ShouldNotAppear");
Logger::getInstance().setEnabled(true);
std::ifstream f("elevator_simulator.log");
std::string line;
bool found = false;
while (std::getline(f, line)) {
if (line.find("ShouldNotAppear") != std::string::npos) {
found = true;
break;
}
}
EXPECT_FALSE(found);
}