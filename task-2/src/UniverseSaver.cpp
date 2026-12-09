#include "UniverseSaver.h"
#include <fstream>
#include <stdexcept>
#include <limits>

using std::ofstream;
using std::runtime_error;
using std::numeric_limits;

void UniverseSaver::save(const string& filename,
                         const Game& game) const {
    ofstream file(filename);
    if (!file.is_open()) {
        throw runtime_error("Cannot open file: " + filename);
    }
    file << "#Life 1.06\n";
    file << "#N " << game.getName() << "\n";
    file << "#R B";
    for (int count : game.getBirthRules()) {
        file << count;
    }
    file << "/S";
    for (int count : game.getSurvivalRules()) {
        file << count;
    }
    file << "\n";
    const CellBoard& board = game.getBoard();
    for (int y = 0; y < board.getHeight(); ++y) {
        for (int x = 0; x < board.getWidth(); ++x) {
            if (board.getCell(x, y).isAlive()) {
                long long originalX = static_cast<long long>(x)
                                      - game.getOffsetX();
                long long originalY = static_cast<long long>(y)
                                      - game.getOffsetY();
                if (originalX < numeric_limits<int>::min() ||
                    originalX > numeric_limits<int>::max() ||
                    originalY < numeric_limits<int>::min() ||
                    originalY > numeric_limits<int>::max()) {
                    throw runtime_error("Cell coordinates are out of range");
                    }
                file << originalX << " " << originalY << "\n";
            }
        }
    }

    file.close();

    if (!file) {
        throw runtime_error("Error writing file: " + filename);
    }
}