#pragma once

#include "Command.h"

#include <string>
#include <memory>

using std::unique_ptr;
using std::string;

class TickCommand : public Command {
public:
    TickCommand(int iterations = 1);

    CommandResult execute(
        Operations& operations
    ) const override;

private:
    int iterations;
};

class DumpCommand : public Command {
public:
    DumpCommand(const string& filename);

    CommandResult execute(
        Operations& operations
    ) const override;

private:
    string filename;
};

class ExitCommand : public Command {
public:
    CommandResult execute(
        Operations& operations
    ) const override;
};

class HelpCommand : public Command {
public:
    CommandResult execute(
        Operations& operations
    ) const override;
};

unique_ptr<Command> createCommand(const string& line);