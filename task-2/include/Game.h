//
// Created by smoro on 06.12.2026.
//

#pragma once

#include "CellBoard.h"
#include "Universe.h"
#include <vector>
#include <string>

using std::vector;

class Game {
public:
    Game(int width, int height);
    Game(const Universe& universe);

    void setCell(int x, int y, Cell::State newState);
    void setRules(const vector<int>& birthCounts,
                  const vector<int>& survivalCounts);

    void tick();

    const CellBoard& getBoard() const;
    int getGeneration() const;

    const string& getName() const;

    const vector<int>& getBirthRules() const;
    const vector<int>& getSurvivalRules() const;

    int getOffsetX() const;
    int getOffsetY() const;

private:
    CellBoard board;
    vector<int> birthRules;
    vector<int> survivalRules;
    int generation;
    string name;
    int offsetX;
    int offsetY;
    bool containsRule(const vector<int>& rules, int count) const;
};
