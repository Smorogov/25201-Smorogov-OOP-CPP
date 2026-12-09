#pragma once

#include "Universe.h"

class UniverseLoader {
public:
    Universe load(const string& filename,
    vector<string>& warnings) const;
};