#pragma once

#include "Game.h"
#include <ostream>

using std::ostream;

class ConsoleView {
public:
    void print(const Game& game, ostream& output) const;
};