#pragma once

#include <string>
using std::string;
class Operations;

enum class CommandAction {
    Continue,
    ShowBoard,
    Exit
};

struct CommandResult {
    CommandAction action;
    string message;

    CommandResult(
        CommandAction action,
        const string& message = ""
    )
        : action(action), message(message) {}
};

class Command {
public:
    virtual ~Command() = default;

    virtual CommandResult execute(
        Operations& operations
    ) const = 0;
};