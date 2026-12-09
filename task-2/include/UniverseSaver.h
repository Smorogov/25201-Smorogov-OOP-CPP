#pragma once

#include "Game.h"
#include <string>

using std::string;

class UniverseSaver {
public:
    void save(const string& filename,
              const Game& game) const;
};