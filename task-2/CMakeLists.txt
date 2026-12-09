cmake_minimum_required(VERSION 3.24)

project(Lab3 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)

FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/release-1.12.1.zip
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)

set(BUILD_GMOCK OFF)

FetchContent_MakeAvailable(googletest)

add_library(lifeCore
        include/Cell.h
        include/CellBoard.h
        include/Game.h
        include/Universe.h
        include/UniverseLoader.h
        include/UniverseSaver.h
        include/ConsoleView.h
        include/GameEngine.h
        include/Command.h
        include/Commands.h

        src/Cell.cpp
        src/CellBoard.cpp
        src/Game.cpp
        src/Universe.cpp
        src/UniverseLoader.cpp
        src/UniverseSaver.cpp
        src/ConsoleView.cpp
        src/GameEngine.cpp
        src/Commands.cpp
)

target_include_directories(lifeCore PUBLIC include)

add_executable(Lab3 main.cpp)
target_link_libraries(Lab3 PRIVATE lifeCore)

add_executable(testBoard tests/TestBoard.cpp)
target_link_libraries(testBoard PRIVATE lifeCore GTest::gtest_main)

add_executable(testGame tests/TestGame.cpp)
target_link_libraries(testGame PRIVATE lifeCore GTest::gtest_main)

add_executable(testUniverseLoader tests/TestUniverseLoader.cpp)
target_link_libraries(testUniverseLoader PRIVATE lifeCore GTest::gtest_main)

add_executable(testUniverseSaver tests/TestUniverseSaver.cpp)
target_link_libraries(testUniverseSaver PRIVATE lifeCore GTest::gtest_main)

add_executable(testConsoleView tests/TestConsoleView.cpp)
target_link_libraries(testConsoleView PRIVATE lifeCore GTest::gtest_main)

add_executable(testGameEngine tests/TestGameEngine.cpp)
target_link_libraries(testGameEngine PRIVATE lifeCore GTest::gtest_main)

enable_testing()

include(GoogleTest)

gtest_discover_tests(testBoard)
gtest_discover_tests(testGame)
gtest_discover_tests(testUniverseLoader)
gtest_discover_tests(testUniverseSaver)
gtest_discover_tests(testConsoleView)
gtest_discover_tests(testGameEngine)