#include "CellBoard.h"
#include <gtest/gtest.h>
#include <stdexcept>

using std::invalid_argument;
using std::out_of_range;

TEST(CellBoardTest, Constructor) {
    CellBoard board(5, 5);

    EXPECT_EQ(board.getWidth(), 5);
    EXPECT_EQ(board.getHeight(), 5);
}

TEST(CellBoardTest, InitialState) {
    CellBoard board(5, 5);

    for (int y = 0; y < board.getHeight(); ++y) {
        for (int x = 0; x < board.getWidth(); ++x) {
            EXPECT_FALSE(board.getCell(x, y).isAlive());
        }
    }
}

TEST(CellBoardTest, SetCell) {
    CellBoard board(5, 5);

    board.setCell(2, 3, Cell::Alive);
    EXPECT_TRUE(board.getCell(2, 3).isAlive());

    board.setCell(2, 3, Cell::Dead);
    EXPECT_FALSE(board.getCell(2, 3).isAlive());
}

TEST(CellBoardTest, CountAliveNeighbors) {
    CellBoard board(5, 5);

    board.setCell(1, 1, Cell::Alive);
    board.setCell(2, 1, Cell::Alive);
    board.setCell(3, 1, Cell::Alive);

    EXPECT_EQ(board.countAliveNeighbors(2, 2), 3);
}

TEST(CellBoardTest, ToroidalNeighbors) {
    CellBoard board(5, 5);

    board.setCell(4, 4, Cell::Alive);
    board.setCell(0, 4, Cell::Alive);
    board.setCell(4, 0, Cell::Alive);

    EXPECT_EQ(board.countAliveNeighbors(0, 0), 3);
    EXPECT_EQ(board.countAliveNeighbors(2, 2), 0);
}

TEST(CellBoardTest, InvalidCoordinates) {
    CellBoard board(5, 5);

    EXPECT_THROW(board.getCell(-1, 0), out_of_range);
    EXPECT_THROW(board.getCell(0, -1), out_of_range);
    EXPECT_THROW(board.getCell(5, 0), out_of_range);
    EXPECT_THROW(board.getCell(0, 5), out_of_range);

    EXPECT_THROW(board.setCell(-1, 0, Cell::Alive), out_of_range);
    EXPECT_THROW(board.countAliveNeighbors(5, 5), out_of_range);
}

TEST(CellBoardTest, InvalidBoardSize) {
    EXPECT_THROW(CellBoard(0, 5), invalid_argument);
    EXPECT_THROW(CellBoard(5, 0), invalid_argument);
    EXPECT_THROW(CellBoard(-1, 5), invalid_argument);
    EXPECT_THROW(CellBoard(5, -1), invalid_argument);
}