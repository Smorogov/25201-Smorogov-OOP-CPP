#include "Commands.h"
#include "GameEngine.h"
#include <sstream>
#include <stdexcept>

using std::istringstream;
using std::invalid_argument;

TickCommand::TickCommand(int iterations)
    : iterations(iterations) {}

bool TickCommand::execute(GameEngine& engine,
                          ostream& output) const {
    engine.tick(iterations);
    engine.print(output);

    return true;
}

DumpCommand::DumpCommand(const string& filename)
    : filename(filename) {}

bool DumpCommand::execute(GameEngine& engine,
                          ostream& output) const {
    engine.dump(filename);

    output << "Universe saved to " << filename << "\n";

    return true;
}

bool ExitCommand::execute(GameEngine&,
                          ostream& output) const {
    output << "Exiting game...\n";

    return false;
}

bool HelpCommand::execute(GameEngine&,
                          ostream& output) const {
    output << "Available commands:\n";
    output << "tick [n] or t [n] - calculate n generations "
              "(default: 1)\n";
    output << "dump filename - save the universe\n";
    output << "help - show available commands\n";
    output << "exit - exit the game\n";

    return true;
}

unique_ptr<Command> createCommand(const string& line) {
    istringstream stream(line);

    string commandName;

    if (!(stream >> commandName)) {
        return nullptr;
    }

    if (commandName == "tick" || commandName == "t") {
        string argument;

        if (!(stream >> argument)) {
            return unique_ptr<Command>(new TickCommand());
        }

        istringstream numberStream(argument);

        int iterations;
        string extra;

        if (!(numberStream >> iterations) ||
            (numberStream >> extra) ||
            iterations < 0 ||
            (stream >> extra)) {
            throw invalid_argument("Invalid number of iterations");
            }

        return unique_ptr<Command>(new TickCommand(iterations));
    }

    if (commandName == "dump") {
        string filename;
        string extra;

        if (!(stream >> filename) || (stream >> extra)) {
            throw invalid_argument("Usage: dump filename");
        }

        return unique_ptr<Command>(new DumpCommand(filename));
    }

    if (commandName == "exit") {
        string extra;

        if (stream >> extra) {
            throw invalid_argument("Usage: exit");
        }

        return unique_ptr<Command>(new ExitCommand());
    }

    if (commandName == "help") {
        string extra;

        if (stream >> extra) {
            throw invalid_argument("Usage: help");
        }

        return unique_ptr<Command>(new HelpCommand());
    }

    throw invalid_argument("Unknown command: " + commandName);
}
