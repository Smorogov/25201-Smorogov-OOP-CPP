
#include "UniverseLoader.h"

#include <fstream>
#include <sstream>
#include <set>
#include <limits>
#include <stdexcept>
#include <algorithm>

using std::ifstream;
using std::istringstream;
using std::set;
using std::numeric_limits;
using std::pair;
using size_type = string::size_type;
using std::getline;
using std::runtime_error;
using std::min;
using std::max;

namespace {
    string trim(const string& value) {
        size_type first = value.find_first_not_of(" \t\r\n");
        if (first == string::npos) {
            return "";
        }
        size_type last = value.find_last_not_of(" \t\r\n");
        return value.substr(first, last - first + 1);
    }

    bool parseDigitSequence(const string& text, vector<int>& values) {
        bool used[9] = {false};
        values.clear();
        for (char c : text) {
            if (c < '0' || c > '8') {
                return false;
            }
            int number = c - '0';
            if (used[number]) {
                return false;
            }
            used[number] = true;
            values.push_back(number);
        }
        return true;
    }

    bool parseRules(const string& text,
                    vector<int>& birthRules,
                    vector<int>& survivalRules) {

        if (text.empty() || text[0] != 'B') {
            return false;
        }
        size_type slash = text.find('/');
        if (slash == string::npos ||
            slash + 1 >= text.size() ||
            text[slash + 1] != 'S') {
            return false;
            }

        string birthText = text.substr(1, slash - 1);
        string survivalText = text.substr(slash + 2);

        vector<int> newBirthRules;
        vector<int> newSurvivalRules;

        if (!parseDigitSequence(birthText, newBirthRules) ||
            !parseDigitSequence(survivalText, newSurvivalRules)) {
            return false;
            }

        birthRules = newBirthRules;
        survivalRules = newSurvivalRules;

        return true;
    }

}

Universe UniverseLoader::load(const string& filename,
                              vector<string>& warnings) const {
    Universe universe;
    warnings.clear();

    ifstream file(filename);

    if (!file.is_open()) {
        throw runtime_error("Cannot open file: " + filename);
    }

    string line;

    if (!getline(file, line) || trim(line) != "#Life 1.06") {
        throw runtime_error("Invalid Life 1.06 header");
    }

    bool nameFound = false;
    bool rulesFound = false;
    set<pair<int, int>> uniqueCells;
    while (getline(file, line)) {
        line = trim(line);
        if (line.empty()) {
            continue;
        }
        if (line.substr(0, 3) == "#N ") {
            universe.name = trim(line.substr(3));
            nameFound = !universe.name.empty();

            if (!nameFound) {
                universe.name = "Unnamed universe";
            }

            continue;
        }
        if (line.substr(0, 3) == "#R ") {
            string ruleText = trim(line.substr(3));

            if (!parseRules(ruleText,
                            universe.birthRules,
                            universe.survivalRules)) {
                throw runtime_error("Invalid transition rules: " + ruleText);
                            }

            rulesFound = true;

            continue;

        }
        if (line == "#N" || line == "#R") {
            continue;
        }
        
        istringstream stream(line);

        int x;
        int y;
        string extra;

        if (!(stream >> x >> y) || (stream >> extra)) {
            throw runtime_error("Invalid cell coordinates: " + line);
        }

        pair<int, int> cell(x, y);

        if (!uniqueCells.insert(cell).second) {
            warnings.push_back("Duplicate cell coordinates: " + line);
            continue;
        }
        universe.aliveCells.push_back(cell);
    }

    if (!nameFound) {
        warnings.push_back("Universe name is missing.");
    }

    if (!rulesFound) {
        warnings.push_back("Transition rules are missing.");
    }
    if (file.bad() || !file.eof()) {
        throw runtime_error("Error reading file: " + filename);
    }

    if (!universe.aliveCells.empty()) {
        int minX = universe.aliveCells[0].first;
        int maxX = universe.aliveCells[0].first;

        int minY = universe.aliveCells[0].second;
        int maxY = universe.aliveCells[0].second;

        for (const pair<int, int>& cell : universe.aliveCells) {
            minX = min(minX, cell.first);
            maxX = max(maxX, cell.first);

            minY = min(minY, cell.second);
            maxY = max(maxY, cell.second);
        }
        const int padding = 2;

        long long width = static_cast<long long>(maxX)
                          - minX + 1 + 2 * padding;

        long long height = static_cast<long long>(maxY)
                           - minY + 1 + 2 * padding;

        long long offsetX = static_cast<long long>(padding) - minX;
        long long offsetY = static_cast<long long>(padding) - minY;

        if (width > numeric_limits<int>::max() ||
            height > numeric_limits<int>::max() ||
            offsetX > numeric_limits<int>::max() ||
            offsetY > numeric_limits<int>::max()) {
            throw runtime_error("Universe is too large");
            }

        universe.width = static_cast<int>(width);
        universe.height = static_cast<int>(height);

        universe.offsetX = static_cast<int>(offsetX);
        universe.offsetY = static_cast<int>(offsetY);
    }

    return universe;

}
