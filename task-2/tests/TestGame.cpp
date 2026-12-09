#include "Game.h"
#include "Universe.h"
#include <gtest/gtest.h>

TEST(GameTest, InitialGeneration) {
    Game game(7, 7);

    EXPECT_EQ(game.getGeneration(), 0);
}

TEST(GameTest, GenerationIncrement) {
    Game game(7, 7);

    game.tick();
    EXPECT_EQ(game.getGeneration(), 1);

    game.tick();
    EXPECT_EQ(game.getGeneration(), 2);
}

TEST(GameTest, Blinker) {
    Game game(7, 7);

    game.setCell(2, 3, Cell::Alive);
    game.setCell(3, 3, Cell::Alive);
    game.setCell(4, 3, Cell::Alive);

    game.tick();

    for (int y = 0; y < 7; ++y) {
        for (int x = 0; x < 7; ++x) {
            bool expected = (x == 3 && y >= 2 && y <= 4);

            EXPECT_EQ(game.getBoard().getCell(x, y).isAlive(),
                      expected);
        }
    }

    game.tick();

    for (int y = 0; y < 7; ++y) {
        for (int x = 0; x < 7; ++x) {
            bool expected = (y == 3 && x >= 2 && x <= 4);

            EXPECT_EQ(game.getBoard().getCell(x, y).isAlive(),
                      expected);
        }
    }
}

TEST(GameTest, Birth) {
    Game game(7, 7);

    game.setCell(2, 2, Cell::Alive);
    game.setCell(3, 2, Cell::Alive);
    game.setCell(4, 2, Cell::Alive);

    game.tick();

    EXPECT_TRUE(game.getBoard().getCell(3, 3).isAlive());
}

TEST(GameTest, SurvivalTwo) {
    Game game(7, 7);

    game.setCell(3, 3, Cell::Alive);
    game.setCell(2, 3, Cell::Alive);
    game.setCell(4, 3, Cell::Alive);

    game.tick();

    EXPECT_TRUE(game.getBoard().getCell(3, 3).isAlive());
}

TEST(GameTest, SurvivalThree) {
    Game game(7, 7);

    game.setCell(3, 3, Cell::Alive);
    game.setCell(2, 3, Cell::Alive);
    game.setCell(4, 3, Cell::Alive);
    game.setCell(3, 2, Cell::Alive);

    game.tick();

    EXPECT_TRUE(game.getBoard().getCell(3, 3).isAlive());
}

TEST(GameTest, Loneliness) {
    Game game(7, 7);

    game.setCell(3, 3, Cell::Alive);
    game.setCell(2, 3, Cell::Alive);

    game.tick();

    EXPECT_FALSE(game.getBoard().getCell(3, 3).isAlive());
}

TEST(GameTest, Overpopulation) {
    Game game(7, 7);

    game.setCell(3, 3, Cell::Alive);
    game.setCell(2, 3, Cell::Alive);
    game.setCell(4, 3, Cell::Alive);
    game.setCell(3, 2, Cell::Alive);
    game.setCell(3, 4, Cell::Alive);

    game.tick();

    EXPECT_FALSE(game.getBoard().getCell(3, 3).isAlive());
}

TEST(GameTest, NoBirth) {
    Game game(7, 7);

    game.setCell(2, 3, Cell::Alive);
    game.setCell(4, 3, Cell::Alive);

    game.tick();

    EXPECT_FALSE(game.getBoard().getCell(3, 3).isAlive());
}

TEST(GameTest, CustomBirth) {
    Game game(7, 7);

    game.setRules({2}, {1});

    game.setCell(2, 3, Cell::Alive);
    game.setCell(4, 3, Cell::Alive);

    game.tick();

    EXPECT_TRUE(game.getBoard().getCell(3, 3).isAlive());
}

TEST(GameTest, CustomSurvival) {
    Game game(7, 7);

    game.setRules({2}, {1});

    game.setCell(3, 3, Cell::Alive);
    game.setCell(2, 3, Cell::Alive);

    game.tick();

    EXPECT_TRUE(game.getBoard().getCell(3, 3).isAlive());
}

TEST(GameTest, EmptyBoard) {
    Game game(7, 7);

    game.tick();

    for (int y = 0; y < 7; ++y) {
        for (int x = 0; x < 7; ++x) {
            EXPECT_FALSE(game.getBoard().getCell(x, y).isAlive());
        }
    }
}

TEST(GameTest, StableBlock) {
    Game game(7, 7);

    game.setCell(2, 2, Cell::Alive);
    game.setCell(3, 2, Cell::Alive);
    game.setCell(2, 3, Cell::Alive);
    game.setCell(3, 3, Cell::Alive);

    game.tick();

    for (int y = 0; y < 7; ++y) {
        for (int x = 0; x < 7; ++x) {
            bool expected = (x >= 2 && x <= 3 &&
                             y >= 2 && y <= 3);

            EXPECT_EQ(game.getBoard().getCell(x, y).isAlive(),
                      expected);
        }
    }
}
TEST(GameTest, ConstructorFromUniverse) {
    Universe universe;

    universe.width = 7;
    universe.height = 5;

    universe.offsetX = 5;
    universe.offsetY = 4;

    universe.birthRules = {2};
    universe.survivalRules = {1};

    universe.aliveCells = {
            {-3, -2},
            {-1, -2}
    };

    Game game(universe);

    EXPECT_EQ(game.getBoard().getWidth(), 7);
    EXPECT_EQ(game.getBoard().getHeight(), 5);
    EXPECT_EQ(game.getGeneration(), 0);

    for (int y = 0; y < 5; ++y) {
        for (int x = 0; x < 7; ++x) {
            bool expected = (y == 2 && (x == 2 || x == 4));

            EXPECT_EQ(game.getBoard().getCell(x, y).isAlive(),
                      expected);
        }
    }

    game.tick();

    EXPECT_TRUE(game.getBoard().getCell(3, 2).isAlive());
    EXPECT_FALSE(game.getBoard().getCell(2, 2).isAlive());
    EXPECT_FALSE(game.getBoard().getCell(4, 2).isAlive());

    EXPECT_EQ(game.getGeneration(), 1);
}