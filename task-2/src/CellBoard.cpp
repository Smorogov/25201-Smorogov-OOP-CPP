
#include "CellBoard.h"
#include <stdexcept>

using std::invalid_argument;
using std::out_of_range;

CellBoard::CellBoard(int newWidth, int newHeight)
    : width(newWidth), height(newHeight) {
    if (width <= 0 || height <= 0) {
        throw invalid_argument("Invalid board size");
    }
    cells.assign(height, vector<Cell>(width));
}

int CellBoard::getWidth() const {
    return width;
}

int CellBoard::getHeight() const {
    return height;
}

const Cell& CellBoard::getCell(int x, int y) const {
    checkCoordinates(x, y);
    return cells[y][x];
}

void CellBoard::setCell(int x, int y, Cell::State newState) {
    checkCoordinates(x, y);
    cells[y][x].setState(newState);
}

int CellBoard::countAliveNeighbors(int x, int y) const {
    checkCoordinates(x, y);
    int alive = 0;
    for (int dy = -1; dy <= 1; ++dy) {
        for (int dx = -1; dx <= 1; ++dx) {
            if (dx == 0 && dy == 0) {
                continue;
            }
            int nx = (x + dx + width) % width;
            int ny = (y + dy + height) % height;
            if (cells[ny][nx].isAlive()) {
                ++alive;
            }
        }
    }

    return alive;
}

void CellBoard::checkCoordinates(int x, int y) const {
    if (x < 0 || x >= width || y < 0 || y >= height) {
        throw out_of_range("Invalid cell coordinates");
    }
}
