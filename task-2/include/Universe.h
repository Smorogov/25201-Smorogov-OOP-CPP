//
// Created by smoro on 07.12.2026.
//

#pragma once

#include <string>
#include <vector>
#include <utility>

using std::string;
using std::vector;
using std::pair;

struct Universe {
    string name;

    int width;
    int height;

    int offsetX;
    int offsetY;

    vector<int> birthRules;
    vector<int> survivalRules;

    vector<pair<int, int>> aliveCells;

    Universe();
};