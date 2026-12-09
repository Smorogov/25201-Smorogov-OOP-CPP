#pragma once

#include <cstddef>
#include <string>
#include <vector>

using std::size_t;
using std::string;
using std::vector;

struct ConverterCommand {
    string name;
    vector<string> arguments;
    size_t lineNumber;
};

class ConfigParser {
public:
    vector<ConverterCommand> parse(const string& filename) const;
};

