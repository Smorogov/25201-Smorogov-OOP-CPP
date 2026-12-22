#include "SoundProcessor.h"
#include "Exceptions.h"

#include <iostream>
#include <string>
#include <vector>

using std::cerr;
using std::cout;
using std::endl;
using std::string;
using std::vector;

int main(int argc, char* argv[]) {
    try {
        SoundProcessor processor;
        if (argc == 2 && string(argv[1]) == "-h") {
            processor.printHelp(cout);
            return 0;
        }
        if (argc < 5 || string(argv[1]) != "-c") {
            throw CommandLineException("Invalid command line arguments");
        }
        string configFilename = argv[2];
        string outputFilename = argv[3];
        vector<string> inputFilenames;
        for (int i = 4; i < argc; ++i) {
            inputFilenames.push_back(argv[i]);
        }
        processor.run(
            configFilename,
            outputFilename,
            inputFilenames
        );

        return 0;
    }
    catch (const AppException& exception) {
        cerr << "Error: " << exception.what() << endl;
        return exception.getExitCode();
    }
    catch (const std::exception& exception) {
        cerr << "Unexpected error: " << exception.what() << endl;
        return 1;
    }
}