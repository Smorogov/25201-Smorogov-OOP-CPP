#pragma once

#include "Command.h"
#include <string>
#include <memory>

using std::unique_ptr;
using std::string;

class TickCommand : public Command {
public:
    TickCommand(int iterations = 1);
    bool execute(GameEngine& engine,
                 ostream& output) const override;

private:
    int iterations;
};

class DumpCommand : public Command {
public:
    DumpCommand(const string& filename);
    bool execute(GameEngine& engine,
                 ostream& output) const override;

private:
    string filename;
};

class ExitCommand : public Command {
public:
    bool execute(GameEngine& engine,
                 ostream& output) const override;
};

class HelpCommand : public Command {
public:
    bool execute(GameEngine& engine,
                 ostream& output) const override;
};

unique_ptr<Command> createCommand(const string& line);