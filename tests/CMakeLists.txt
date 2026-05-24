add_executable(elevator_tests
        test_main.cpp
        test_elevator.cpp
        test_dispatcher.cpp
        test_building.cpp
        test_logger.cpp
        test_strategy.cpp
)

target_link_libraries(elevator_tests
        gtest_main
        elevator_lib
        Threads::Threads
)

target_include_directories(elevator_tests PRIVATE ${CMAKE_SOURCE_DIR}/include)

add_test(NAME ElevatorUnitTests COMMAND elevator_tests)