cmake_minimum_required(VERSION 3.10)
project(ElevatorSimulator VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(THREADS_PREFER_PTHREAD_FLAG ON)
find_package(Threads REQUIRED)

set(INCLUDE_DIR ${CMAKE_SOURCE_DIR}/include)
set(SRC_DIR ${CMAKE_SOURCE_DIR}/src)

set(SOURCES
        ${SRC_DIR}/Building.cpp
        ${SRC_DIR}/Elevator.cpp
        ${SRC_DIR}/Dispatcher.cpp
        ${SRC_DIR}/ConsoleView.cpp
        ${SRC_DIR}/Logger.cpp
        ${SRC_DIR}/Strategy.cpp
)

add_library(elevator_lib STATIC ${SOURCES})
target_include_directories(elevator_lib PRIVATE ${INCLUDE_DIR})
target_link_libraries(elevator_lib Threads::Threads)

add_executable(elevator_simulator ${SRC_DIR}/main.cpp)
target_link_libraries(elevator_simulator elevator_lib)
target_include_directories(elevator_simulator PRIVATE ${INCLUDE_DIR})

include(FetchContent)
FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG v1.14.0
)
FetchContent_MakeAvailable(googletest)

enable_testing()
add_subdirectory(tests)