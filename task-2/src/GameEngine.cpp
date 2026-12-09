#include "GameEngine.h"
#include "Commands.h"
#include <stdexcept>
#include <exception>
#include <memory>

using std::exception;
using std::getline;
using std::unique_ptr;

using std::invalid_argument;

GameEngine::GameEngine(const Universe& universe)
    : game(universe){}

void GameEngine::offline(int iterations,
                         const string& filename) {
    tick(iterations);
    saver.save(filename, game);
}

void GameEngine::tick(int iterations) {
    if (iterations < 0) {
        throw invalid_argument("Invalid number of iterations");
    }

    for (int i = 0; i < iterations; ++i) {
        game.tick();
    }
}

void GameEngine::print(ostream& output) const {
    view.print(game, output);
}

void GameEngine::dump(const string& filename) const {
    saver.save(filename, game);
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

            if (!command->execute(*this, output)) {
                break;
            }
        } catch (const exception& error) {
            output << "Error: " << error.what() << "\n";
        }
    }
}