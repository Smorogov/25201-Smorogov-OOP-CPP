#include "UniverseSaver.h"
#include "UniverseLoader.h"
#include "Universe.h"
#include "Game.h"
#include <gtest/gtest.h>
#include <fstream>
#include <sstream>
#include <cstdio>
#include <stdexcept>
#include <string>
#include <vector>

using std::ifstream;
using std::ostringstream;
using std::remove;
using std::runtime_error;
using std::string;
using std::vector;

class UniverseSaverTest : public testing::Test {
protected:
    UniverseSaver saver;
    string filename;

    void SetUp() override {
        filename = "testUniverseSaver" +
                   string(testing::UnitTest::GetInstance()
                          ->current_test_info()->name()) +
                   ".life";
    }

    void TearDown() override {
        remove(filename.c_str());
    }

    string readFile() {
        ifstream file(filename);

        if (!file.is_open()) {
            throw runtime_error("Cannot open test file");
        }

        ostringstream content;
        content << file.rdbuf();

        if (!content || file.bad()) {
            throw runtime_error("Cannot read test file");
        }

        return content.str();
    }
};

TEST_F(UniverseSaverTest, SaveUniverse) {
    Universe universe;

    universe.name = "Test universe";
    universe.width = 7;
    universe.height = 6;

    universe.offsetX = 5;
    universe.offsetY = -48;

    universe.birthRules = {3, 6};
    universe.survivalRules = {1, 2, 5};

    universe.aliveCells = {{-3, 50}, {-1, 51}};

    Game game(universe);

    saver.save(filename, game);

    EXPECT_EQ(readFile(),
              "#Life 1.06\n"
              "#N Test universe\n"
              "#R B36/S125\n"
              "-3 50\n"
              "-1 51\n");
}

TEST_F(UniverseSaverTest, SaveAfterTick) {
    Game game(7, 7);

    game.setCell(2, 3, Cell::Alive);
    game.setCell(3, 3, Cell::Alive);
    game.setCell(4, 3, Cell::Alive);

    game.tick();

    saver.save(filename, game);

    EXPECT_EQ(readFile(),
              "#Life 1.06\n"
              "#N Unnamed universe\n"
              "#R B3/S23\n"
              "3 2\n"
              "3 3\n"
              "3 4\n");

    EXPECT_EQ(game.getGeneration(), 1);
}

TEST_F(UniverseSaverTest, EmptyUniverse) {
    Game game(5, 5);

    game.setCell(2, 2, Cell::Alive);
    saver.save(filename, game);

    game.setCell(2, 2, Cell::Dead);
    saver.save(filename, game);

    EXPECT_EQ(readFile(),
              "#Life 1.06\n"
              "#N Unnamed universe\n"
              "#R B3/S23\n");
}

TEST_F(UniverseSaverTest, SaveAndLoad) {
    Universe universe;

    universe.name = "Blinker";
    universe.width = 7;
    universe.height = 5;

    universe.offsetX = 5;
    universe.offsetY = 4;

    universe.aliveCells = {
        {-3, -2}, {-2, -2}, {-1, -2}
    };

    Game game(universe);

    saver.save(filename, game);

    UniverseLoader loader;
    vector<string> warnings;

    Universe loadedUniverse = loader.load(filename, warnings);

    EXPECT_EQ(loadedUniverse.name, universe.name);
    EXPECT_EQ(loadedUniverse.birthRules, universe.birthRules);
    EXPECT_EQ(loadedUniverse.survivalRules, universe.survivalRules);
    EXPECT_EQ(loadedUniverse.aliveCells, universe.aliveCells);

    EXPECT_TRUE(warnings.empty());
}

TEST_F(UniverseSaverTest, InvalidPath) {
    Game game(5, 5);

    saver.save(filename, game);

    EXPECT_THROW(
        saver.save(filename + "/result.life", game),
        runtime_error
    );
}