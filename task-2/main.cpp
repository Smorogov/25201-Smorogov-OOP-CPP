#include "GameEngine.h"
#include "Universe.h"
#include "UniverseLoader.h"
#include <iostream>
#include <string>
#include <sstream>
#include <stdexcept>
#include <exception>
#include <vector>
#include <ostream>

using std::cin;
using std::cout;
using std::cerr;
using std::string;
using std::istringstream;
using std::invalid_argument;
using std::exception;
using std::vector;
using std::ostream;

namespace {
    struct LaunchOptions {
        string inputFilename;
        string outputFilename;
        int iterations = -1;
    };

    LaunchOptions parseArguments(int argc, char* argv[]) {
        LaunchOptions options;
        for (int i = 1; i < argc; ++i) { // с 1 аргумента так как 0 - это имя программы
            string argument = argv[i];
            if (argument == "-i" || argument == "-o") {
                if (i + 1 >= argc) {
                    throw invalid_argument("Missing argument value");
                }

                string value = argv[++i];

                if (argument == "-i") {
                    argument = "--iterations=" + value;
                } else {
                    argument = "--output=" + value;
                } // преобразуем короткий вариант в длинный
            }

            if (argument.find("--iterations=") == 0) {
                if (options.iterations != -1) {
                    throw invalid_argument("Duplicate iterations");
                }

                istringstream stream(argument.substr(13));
                string extra;

                if (!(stream >> options.iterations) ||
                    options.iterations < 0 ||
                    (stream >> extra)) {
                    throw invalid_argument("Invalid iterations");
                }

            } else if (argument.find("--output=") == 0) {
                if (!options.outputFilename.empty()) {
                    throw invalid_argument("Duplicate output file");
                }

                options.outputFilename = argument.substr(9);

                if (options.outputFilename.empty() ||
                    options.outputFilename[0] == '-') {
                    throw invalid_argument("Invalid output filename");
                }

            } else {
                if (argument.empty() || argument[0] == '-') {
                    throw invalid_argument("Unknown argument: " + argument);
                }

                if (!options.inputFilename.empty()) {
                    throw invalid_argument("Duplicate input file");
                }

                options.inputFilename = argument;
            }
        }

        if (options.iterations != -1 ||
            !options.outputFilename.empty()) {
            if (options.inputFilename.empty() ||
                options.iterations == -1 ||
                options.outputFilename.empty()) {
                throw invalid_argument(
                    "Offline mode requires input, iterations and output");
            }
        }
        return options;
    }

    Universe createDefaultUniverse() {
        Universe universe;
        universe.name = "Blinker";
        universe.width = 10;
        universe.height = 10;
        universe.aliveCells = {
            {4, 5},
            {5, 5},
            {6, 5}
        };
        return universe;
    }
    void printUsage(ostream& output) {
        output << "Usage:\n";
        output << "  Lab3\n";
        output << "  Lab3 --help\n";
        output << "  Lab3 input.life\n";
        output << "  Lab3 input.life -i n -o output.life\n";
        output << "  Lab3 input.life --iterations=n --output=output.life\n";
    }
}


int main(int argc, char* argv[]) {
    try {
        if (argc == 2 && string(argv[1]) == "--help") {
            printUsage(cout);
            return 0;
        }
        LaunchOptions options = parseArguments(argc, argv);
        Universe universe;
        if (options.inputFilename.empty()) {
            universe = createDefaultUniverse();
        } else {
            UniverseLoader loader;
            vector<string> warnings;
            universe = loader.load(options.inputFilename,
                                   warnings);
            for (const string& warning : warnings) {
                cerr << "Warning: " << warning << "\n";
            }
        }
        GameEngine engine(universe);
        if (options.iterations == -1) {
            engine.online(cin, cout);
        } else {
            engine.offline(options.iterations,
                           options.outputFilename);
            cout << "Universe saved to "
                 << options.outputFilename << "\n";
        }
        return 0;
    } catch (const exception& error) {
        cerr << "Error: " << error.what() << "\n";
        printUsage(cerr);
        return 1;
    }
}