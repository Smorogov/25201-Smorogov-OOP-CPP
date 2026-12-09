#pragma once

#include <ostream>

using std::ostream;

class GameEngine;

class Command {
public:
    virtual ~Command() = default;

    virtual bool execute(GameEngine& engine,
                         ostream& output) const = 0;
};