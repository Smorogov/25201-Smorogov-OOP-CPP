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
    EXPECT_NE(result.find("Generation: 0\n"), string::npos);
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

TEST_F(GameEngineTest, BlinkerEvolution) {
    Universe blinker = universe;
    blinker.birthRules = {3};
    blinker.survivalRules = {2, 3};

    GameEngine engine(blinker);

    engine.tick(1);

    EXPECT_EQ(engine.getGeneration(), 1);

    for (int y = 0; y < 7; ++y) {
        for (int x = 0; x < 7; ++x) {
            bool expected = (x == 3 && y >= 2 && y <= 4);

            EXPECT_EQ(engine.getBoard().getCell(x, y).isAlive(),
                      expected);
        }
    }

    engine.tick(1);

    EXPECT_EQ(engine.getGeneration(), 2);

    for (int y = 0; y < 7; ++y) {
        for (int x = 0; x < 7; ++x) {
            bool expected = (y == 3 && x >= 2 && x <= 4);

            EXPECT_EQ(engine.getBoard().getCell(x, y).isAlive(),
                      expected);
        }
    }
}

TEST_F(GameEngineTest, ConwayRules) {
    auto checkCell = [&](const vector<pair<int, int>>& cells,
                         bool expected,
                         const string& description) {
        SCOPED_TRACE(description);

        Universe testUniverse = universe;
        testUniverse.birthRules = {3};
        testUniverse.survivalRules = {2, 3};
        testUniverse.aliveCells = cells;

        GameEngine engine(testUniverse);
        engine.tick(1);

        EXPECT_EQ(engine.getBoard().getCell(3, 3).isAlive(),
                  expected);
    };

    // Рождение при трёх соседях.
    checkCell({{2, 3}, {3, 2}, {4, 3}},
              true, "Birth");

    // Отсутствие рождения при двух соседях.
    checkCell({{2, 3}, {4, 3}},
              false, "No birth");

    // Выживание с двумя соседями.
    checkCell({{3, 3}, {2, 3}, {4, 3}},
              true, "Survival with two neighbors");

    // Выживание с тремя соседями.
    checkCell({{3, 3}, {2, 3}, {4, 3}, {3, 2}},
              true, "Survival with three neighbors");

    // Смерть от одиночества.
    checkCell({{3, 3}, {2, 3}},
              false, "Loneliness");

    // Смерть от перенаселения.
    checkCell({{3, 3}, {2, 3}, {4, 3},
               {3, 2}, {3, 4}},
              false, "Overpopulation");
}

TEST_F(GameEngineTest, CustomRules) {
    Universe customUniverse = universe;
    customUniverse.birthRules = {2};
    customUniverse.survivalRules = {1};

    // Рождения с двумя соседями.
    customUniverse.aliveCells = {{2, 3}, {4, 3}};

    GameEngine birthEngine(customUniverse);
    birthEngine.tick(1);

    EXPECT_TRUE(
        birthEngine.getBoard().getCell(3, 3).isAlive()
    );

    // Выживание с одним соседом.
    customUniverse.aliveCells = {{3, 3}, {2, 3}};

    GameEngine survivalEngine(customUniverse);
    survivalEngine.tick(1);

    EXPECT_TRUE(
        survivalEngine.getBoard().getCell(3, 3).isAlive()
    );
}

TEST_F(GameEngineTest, PrintUniverse) {
    GameEngine engine(universe);

    ostringstream output;
    engine.print(output);

    EXPECT_EQ(output.str(),
              "Name: Blinker\n"
              "Rules: B3/S23\n"
              "Generation: 0\n"
              "\n"
              ".......\n"
              ".......\n"
              ".......\n"
              "..OOO..\n"
              ".......\n"
              ".......\n"
              ".......\n");
}

TEST_F(GameEngineTest, SaveAndLoad) {
    Universe source = universe;

    source.name = "Test universe";
    source.width = 7;
    source.height = 6;

    source.offsetX = 5;
    source.offsetY = -48;

    source.birthRules = {3, 6};
    source.survivalRules = {1, 2, 5};

    source.aliveCells = {
            {-3, 50},
            {-1, 51}
    };

    GameEngine engine(source);

    engine.dump(filename);

    warnings.clear();

    Universe loaded = loader.load(filename, warnings);

    EXPECT_EQ(loaded.name, source.name);
    EXPECT_EQ(loaded.birthRules, source.birthRules);
    EXPECT_EQ(loaded.survivalRules, source.survivalRules);
    EXPECT_EQ(loaded.aliveCells, source.aliveCells);

    EXPECT_TRUE(warnings.empty());
}

TEST_F(GameEngineTest, InvalidSavePath) {
    GameEngine engine(universe);

    EXPECT_THROW(
        engine.dump(filename + "/result.life"),
        std::runtime_error
    );
}