#pragma once

#include "Cell.h"
#include <vector>

using std::vector;

class CellBoard {
public:
    CellBoard(int newWidth, int newHeight);

    int getWidth() const;
    int getHeight() const;

    const Cell& getCell(int x, int y) const;
    void setCell(int x, int y, Cell::State newState);

    int countAliveNeighbors(int x, int y) const;

private:
    int width;
    int height;
    vector<vector<Cell>> cells;

    void checkCoordinates(int x, int y) const;
};
