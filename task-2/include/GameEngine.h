
#pragma once

#include "CellBoard.h"
#include "Universe.h"
#include "Operations.h"

#include <string>
#include <vector>
#include <ostream>
#include <istream>

using std::istream;
using std::string;
using std::ostream;
using std::vector;

class GameEngine : public Operations {
public:
    GameEngine(const Universe& universe);

    void online(istream& input, ostream& output);
    void offline(int iterations, const string& filename);

    void tick(int iterations) override;
    void print(ostream& output) const;
    void dump(const string& filename) const override;

    void setCell(int x, int y, Cell::State newState);

    const CellBoard& getBoard() const;
    int getGeneration() const;

private:
    CellBoard board;

    vector<int> birthRules;
    vector<int> survivalRules;

    int generation;
    string name;

    int offsetX;
    int offsetY;

    bool containsRule(const vector<int>& rules,
                      int count) const;
};