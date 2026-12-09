#include "Game.h"
#include <algorithm>

using std::find;
using std::pair;

Game::Game(int width, int height)
    : board(width, height),
      birthRules{3},
      survivalRules{2, 3},
      generation(0),
      name("Unnamed universe"),
      offsetX(0),
      offsetY(0){}

void Game::setCell(int x, int y, Cell::State newState) {
    board.setCell(x, y, newState);
}

Game::Game(const Universe& universe)
    : Game(universe.width, universe.height) {
    name = universe.name;
    offsetX = universe.offsetX;
    offsetY = universe.offsetY;

    setRules(universe.birthRules,
             universe.survivalRules);

    for (const pair<int, int>& cell : universe.aliveCells) {
        setCell(
            cell.first + offsetX,
            cell.second + offsetY,
            Cell::Alive
        );
    }
}

void Game::setRules(const vector<int>& birthCounts,
                    const vector<int>& survivalCounts) {
    birthRules = birthCounts;
    survivalRules = survivalCounts;
}

void Game::tick() {
    CellBoard nextBoard(board.getWidth(), board.getHeight());

    for (int y = 0; y < board.getHeight(); ++y) {
        for (int x = 0; x < board.getWidth(); ++x) {
            int neighbors = board.countAliveNeighbors(x, y);
            bool willBeAlive;
            if (board.getCell(x, y).isAlive()) {
                willBeAlive = containsRule(survivalRules, neighbors);
            } else {
                willBeAlive = containsRule(birthRules, neighbors);
            }

            if (willBeAlive) {
                nextBoard.setCell(x, y, Cell::Alive);
            }
        }
    }

    board = nextBoard;
    ++generation;
}

const CellBoard& Game::getBoard() const {
    return board;
}

int Game::getGeneration() const {
    return generation;
}

bool Game::containsRule(const vector<int>& rules, int count) const {
    return find(rules.begin(), rules.end(), count) != rules.end();
}

const string& Game::getName() const {
    return name;
}

const vector<int>& Game::getBirthRules() const {
    return birthRules;
}

const vector<int>& Game::getSurvivalRules() const {
    return survivalRules;
}

int Game::getOffsetX() const {
    return offsetX;
}

int Game::getOffsetY() const {
    return offsetY;
}
