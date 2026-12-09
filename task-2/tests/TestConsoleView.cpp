#include "ConsoleView.h"
#include "Game.h"
#include "Universe.h"
#include <gtest/gtest.h>
#include <sstream>

using std::ostringstream;

TEST(ConsoleViewTest, EmptyBoard) {
    Game game(4, 3);
    ConsoleView view;
    ostringstream output;
    view.print(game, output);
    EXPECT_EQ(output.str(),
              "Name: Unnamed universe\n"
              "Rules: B3/S23\n"
              "Generation: 0\n\n"
              "....\n"
              "....\n"
              "....\n");
}

TEST(ConsoleViewTest, CustomUniverse) {
    Universe universe;
    universe.name = "Custom universe";
    universe.width = 4;
    universe.height = 3;
    universe.birthRules = {3, 6};
    universe.survivalRules = {1, 2, 5};
    universe.aliveCells = {{1, 0}, {2, 1}};

    Game game(universe);
    ConsoleView view;
    ostringstream output;

    view.print(game, output);

    EXPECT_EQ(output.str(),
              "Name: Custom universe\n"
              "Rules: B36/S125\n"
              "Generation: 0\n\n"
              ".O..\n"
              "..O.\n"
              "....\n");
}

TEST(ConsoleViewTest, PrintAfterTick) {
    Game game(5, 5);
    ConsoleView view;
    ostringstream output;
    game.setCell(1, 2, Cell::Alive);
    game.setCell(2, 2, Cell::Alive);
    game.setCell(3, 2, Cell::Alive);
    game.tick();
    view.print(game, output);
    EXPECT_EQ(output.str(),
              "Name: Unnamed universe\n"
              "Rules: B3/S23\n"
              "Generation: 1\n\n"
              ".....\n"
              "..O..\n"
              "..O..\n"
              "..O..\n"
              ".....\n");
}