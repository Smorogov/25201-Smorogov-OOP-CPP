cmake_minimum_required(VERSION 4.2)
project(task_1)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(task_1
        main.cpp
        BitArray.cpp
        BitArray.h
)

include(FetchContent)
FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/03597a01ee50ed33e9dfd640b249b4be3799d395.zip
)
FetchContent_MakeAvailable(googletest)

enable_testing()
add_executable(tester_task1
        BitArray.cpp
        BitArray.h
        BitArrayTests.cpp
)
target_link_libraries(
        tester_task1
        GTest::gtest_main
)
include(GoogleTest)
gtest_discover_tests(tester_task1)