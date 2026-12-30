#include "GameEngine.h"
#include "Commands.h"

#include <algorithm>
#include <fstream>
#include <limits>
#include <stdexcept>
#include <exception>
#include <memory>

using std::find;
using std::pair;
using std::ofstream;
using std::numeric_limits;
using std::runtime_error;
using std::invalid_argument;
using std::exception;
using std::getline;
using std::unique_ptr;

GameEngine::GameEngine(const Universe& universe)
    : board(universe.width, universe.height),
      birthRules(universe.birthRules),
      survivalRules(universe.survivalRules),
      generation(0),
      name(universe.name),
      offsetX(universe.offsetX),
      offsetY(universe.offsetY) {

    for (const pair<int, int>& cell : universe.aliveCells) {
        setCell(
            cell.first + offsetX,
            cell.second + offsetY,
            Cell::Alive
        );
    }
}

void GameEngine::setCell(int x, int y, Cell::State newState) {
    board.setCell(x, y, newState);
}

void GameEngine::tick(int iterations) {
    if (iterations < 0) {
        throw invalid_argument("Invalid number of iterations");
    }

    for (int i = 0; i < iterations; ++i) {
        CellBoard nextBoard(board.getWidth(), board.getHeight());

        for (int y = 0; y < board.getHeight(); ++y) {
            for (int x = 0; x < board.getWidth(); ++x) {
                int neighbors = board.countAliveNeighbors(x, y);

                bool willBeAlive;

                if (board.getCell(x, y).isAlive()) {
                    willBeAlive = containsRule(
                        survivalRules, neighbors
                    );
                } else {
                    willBeAlive = containsRule(
                        birthRules, neighbors
                    );
                }

                if (willBeAlive) {
                    nextBoard.setCell(x, y, Cell::Alive);
                }
            }
        }

        board = nextBoard;
        ++generation;
    }
}

bool GameEngine::containsRule(const vector<int>& rules,
                              int count) const {
    return find(rules.begin(), rules.end(), count) != rules.end();
}

const CellBoard& GameEngine::getBoard() const {
    return board;
}

int GameEngine::getGeneration() const {
    return generation;
}

void GameEngine::print(ostream& output) const {
    output << "Name: " << name << "\n";

    output << "Rules: B";
    for (int count : birthRules) {
        output << count;
    }

    output << "/S";
    for (int count : survivalRules) {
        output << count;
    }

    output << "\n";
    output << "Generation: " << generation << "\n\n";

    for (int y = 0; y < board.getHeight(); ++y) {
        for (int x = 0; x < board.getWidth(); ++x) {
            if (board.getCell(x, y).isAlive()) {
                output << 'O';
            } else {
                output << '.';
            }
        }

        output << '\n';
    }
}

void GameEngine::dump(const string& filename) const {
    ofstream file(filename);

    if (!file.is_open()) {
        throw runtime_error("Cannot open file: " + filename);
    }

    file << "#Life 1.06\n";
    file << "#N " << name << "\n";

    file << "#R B";
    for (int count : birthRules) {
        file << count;
    }

    file << "/S";
    for (int count : survivalRules) {
        file << count;
    }

    file << "\n";

    for (int y = 0; y < board.getHeight(); ++y) {
        for (int x = 0; x < board.getWidth(); ++x) {
            if (board.getCell(x, y).isAlive()) {
                long long originalX =
                    static_cast<long long>(x) - offsetX;

                long long originalY =
                    static_cast<long long>(y) - offsetY;

                if (originalX < numeric_limits<int>::min() ||
                    originalX > numeric_limits<int>::max() ||
                    originalY < numeric_limits<int>::min() ||
                    originalY > numeric_limits<int>::max()) {
                    throw runtime_error(
                        "Cell coordinates are out of range"
                    );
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

void GameEngine::offline(int iterations,
                         const string& filename) {
    tick(iterations);
    dump(filename);
}

void GameEngine::online(istream& input, ostream& output) {
    print(output);
    string line;
    while (true) {
        output << "\n> ";
        if (!getline(input, line)) {
            break;
        }
        try {
            unique_ptr<Command> command = createCommand(line);
            if (!command) {
                continue;
            }
            CommandResult result = command->execute(*this);
            output << result.message;
            if (result.action == CommandAction::ShowBoard) {
                print(output);
            }
            if (result.action == CommandAction::Exit) {
                break;
            }
        } catch (const exception& error) {
            output << "Error: " << error.what() << "\n";
        }
    }
}