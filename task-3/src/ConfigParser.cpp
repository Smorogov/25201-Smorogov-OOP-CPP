#include "ConfigParser.h"
#include "Exceptions.h"

#include <fstream>
#include <sstream>

using std::ifstream;
using std::istringstream;
using std::string;
using std::vector;

vector<ConverterCommand> ConfigParser::parse(const string& filename) const {
    ifstream inputFile(filename);

    if (!inputFile.is_open()) {
        throw FileException("Cannot open configuration file: " + filename);
    }

    vector<ConverterCommand> commands;
    string line;
    size_t lineNumber = 0;
    while (std::getline(inputFile, line)) {
        ++lineNumber;
        size_t firstCharacter = line.find_first_not_of(" \t\r");
        if (firstCharacter == string::npos) {
            continue;
        }
        if (line[firstCharacter] == '#') {
            continue;
        }
        istringstream lineStream(line);
        ConverterCommand command;
        command.lineNumber = lineNumber;
        lineStream >> command.name;
        string argument;
        while (lineStream >> argument) {
            command.arguments.push_back(argument);
        }
        commands.push_back(command);
    }
    return commands;
}