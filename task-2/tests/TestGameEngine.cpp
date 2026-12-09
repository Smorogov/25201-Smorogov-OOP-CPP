#include "GameEngine.h"
#include "UniverseLoader.h"
#include "Universe.h"
#include <gtest/gtest.h>
#include <cstdio>
#include <stdexcept>
#include <string>
#include <vector>
#include <utility>
#include <fstream>
#include <sstream>

using std::istringstream;
using std::ostringstream;
using std::remove;
using std::invalid_argument;
using std::string;
using std::vector;
using std::pair;
using std::ifstream;


class GameEngineTest : public testing::Test {
protected:
    Universe universe;
    UniverseLoader loader;
    vector<string> warnings;
    string filename;

    void SetUp() override {
        filename = "testGameEngine" +
                   string(testing::UnitTest::GetInstance()
                          ->current_test_info()->name()) +
                   ".life";

        universe.name = "Blinker";
        universe.width = 7;
        universe.height = 7;

        universe.aliveCells = {
                {2, 3}, {3, 3}, {4, 3}
        };
    }

    void TearDown() override {
        remove(filename.c_str());
    }
};

TEST_F(GameEngineTest, OfflineIterations) {
    GameEngine engine(universe);

    engine.offline(3, filename);

    Universe result = loader.load(filename, warnings);

    vector<pair<int, int>> expectedCells = {
        {3, 2}, {3, 3}, {3, 4}
    };

    EXPECT_EQ(result.aliveCells, expectedCells);
    EXPECT_EQ(result.name, universe.name);
    EXPECT_EQ(result.birthRules, universe.birthRules);
    EXPECT_EQ(result.survivalRules, universe.survivalRules);
    EXPECT_TRUE(warnings.empty());
}

TEST_F(GameEngineTest, ZeroIterations) {
    GameEngine engine(universe);

    engine.offline(0, filename);

    Universe result = loader.load(filename, warnings);

    EXPECT_EQ(result.aliveCells, universe.aliveCells);
    EXPECT_TRUE(warnings.empty());
}

TEST_F(GameEngineTest, NegativeIterations) {
    GameEngine engine(universe);

    remove(filename.c_str());

    EXPECT_THROW(engine.offline(-1, filename),
                 invalid_argument);

    ifstream file(filename);
    EXPECT_FALSE(file.is_open());
}
TEST_F(GameEngineTest, OnlineTicks) {
    GameEngine engine(universe);
    istringstream input("tick\ntick 2\nt\ntick 0\nexit\n");
    ostringstream output;
    engine.online(input, output);
    string result = output.str();
    EXPECT_NE(result.find("Generation: 0\n"), string::npos); // npos- строка не найдена
    EXPECT_NE(result.find("Generation: 1\n"), string::npos);
    EXPECT_NE(result.find("Generation: 3\n"), string::npos);
    EXPECT_NE(result.find("Generation: 4\n"), string::npos);
    ostringstream finalState;
    engine.print(finalState);
    EXPECT_NE(finalState.str().find("Generation: 4\n"),
              string::npos);
}

TEST_F(GameEngineTest, OnlineInvalidCommands) {
    GameEngine engine(universe);
    istringstream input(
        "tick -1\n"
        "hello\n"
        "dump\n"
        "tick\n"
        "exit\n"
    );
    ostringstream output;
    engine.online(input, output);
    string result = output.str();
    EXPECT_NE(result.find("Error: Invalid number of iterations"),string::npos);
    EXPECT_NE(result.find("Error: Unknown command: hello"),string::npos);
    EXPECT_NE(result.find("Error: Usage: dump filename"), string::npos);
    EXPECT_NE(result.find("Generation: 1\n"), string::npos);
}

TEST_F(GameEngineTest, OnlineHelpAndExit) {
    GameEngine engine(universe);
    istringstream input("help\nexit\ntick\n");
    ostringstream output;
    engine.online(input, output);
    string result = output.str();
    EXPECT_NE(result.find("Available commands:"), string::npos);
    EXPECT_NE(result.find("Exiting game..."), string::npos);
    EXPECT_EQ(result.find("Generation: 1\n"), string::npos);
    ostringstream finalState;
    engine.print(finalState);
    EXPECT_NE(finalState.str().find("Generation: 0\n"), string::npos);
}

TEST_F(GameEngineTest, OnlineDump) {
    GameEngine engine(universe);

    istringstream input(
        "tick\n"
        "dump " + filename + "\n"
        "exit\n"
    );

    ostringstream output;

    engine.online(input, output);

    Universe result = loader.load(filename, warnings);

    vector<pair<int, int>> expectedCells = {
        {3, 2}, {3, 3}, {3, 4}
    };

    EXPECT_EQ(result.aliveCells, expectedCells);
    EXPECT_TRUE(warnings.empty());
    EXPECT_NE(output.str().find("Universe saved to " + filename),string::npos);
}