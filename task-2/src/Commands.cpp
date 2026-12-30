
#include "Commands.h"
#include "Operations.h"

#include <sstream>
#include <stdexcept>

using std::istringstream;
using std::invalid_argument;

TickCommand::TickCommand(int iterations)
    : iterations(iterations) {}

CommandResult TickCommand::execute(
    Operations& operations
) const {
    operations.tick(iterations);

    return CommandResult(
        CommandAction::ShowBoard
    );
}

// DumpCommand

DumpCommand::DumpCommand(const string& filename)
    : filename(filename) {}

CommandResult DumpCommand::execute(
    Operations& operations
) const {
    operations.dump(filename);

    return CommandResult(
        CommandAction::Continue,
        "Universe saved to " + filename + "\n"
    );
}

CommandResult ExitCommand::execute(
    Operations&
) const {
    return CommandResult(
        CommandAction::Exit,
        "Exiting game...\n"
    );
}

CommandResult HelpCommand::execute(
    Operations&
) const {
    return CommandResult(
        CommandAction::Continue,
        "Available commands:\n"
        "tick [n] or t [n] - calculate n generations "
        "(default: 1)\n"
        "dump filename - save the universe\n"
        "help - show available commands\n"
        "exit - exit the game\n"
    );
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
            throw invalid_argument(
                "Invalid number of iterations"
            );
        }

        return unique_ptr<Command>(
            new TickCommand(iterations)
        );
    }

    if (commandName == "dump") {
        string filename;
        string extra;

        if (!(stream >> filename) || (stream >> extra)) {
            throw invalid_argument("Usage: dump filename");
        }

        return unique_ptr<Command>(
            new DumpCommand(filename)
        );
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
