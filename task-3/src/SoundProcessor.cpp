#include "SoundProcessor.h"
#include "ConfigParser.h"
#include "Exceptions.h"
#include "WavReader.h"
#include "WavWriter.h"

#include <iostream>
#include <limits>
#include <ostream>
#include <memory>
#include <cstdint>

using std::ostream;
using std::unique_ptr;
using std::vector;
using std::numeric_limits;
using std::size_t;
using std::string;
using std::int16_t;

void SoundProcessor::printHelp(ostream& output) const {
    output << "Usage: sound_processor -h\n";
    output << "       sound_processor -c <config.txt> <output.wav> <input1.wav> [input2.wav ...]\n\n";

    converterRegistry.printHelp(output);
}

void SoundProcessor::run(
    const string& configFilename,
    const string& outputFilename,
    const vector<string>& inputFilenames) const {
    if (inputFilenames.empty()) {
        throw CommandLineException("At least one input file is required");
    }
    ConfigParser configParser;
    vector<ConverterCommand> commands = configParser.parse(configFilename);
    unique_ptr<AudioStream> currentStream(
        new WavReader(inputFilenames[0])
    );
    for (const ConverterCommand& command : commands) {
        vector<string> converterArguments;
        unique_ptr<AudioStream> additionalInput;

        for (const string& argument : command.arguments) {
            if (argument.empty() || argument[0] != '$') {
                converterArguments.push_back(argument);
                continue;
            }

            if (additionalInput) {
                throw ConfigException("Only one additional input is supported at line " + std::to_string(command.lineNumber));
            }

            if (argument.size() < 2) {
                throw ConfigException("Invalid input reference at line " + std::to_string(command.lineNumber));
            }

            size_t inputNumber = 0;

            for (size_t i = 1; i < argument.size(); ++i) {
                if (argument[i] < '0' || argument[i] > '9') {
                    throw ConfigException("Invalid input reference at line " + std::to_string(command.lineNumber));
                }

                size_t digit = static_cast<size_t>(argument[i] - '0');

                if (inputNumber > (numeric_limits<size_t>::max() - digit) / 10) {
                    throw ConfigException("Input reference is too large");
                }

                inputNumber = inputNumber * 10 + digit;
            }

            if (inputNumber == 0 || inputNumber > inputFilenames.size()) {
                throw ConfigException("Input file reference is out of range at line " + std::to_string(command.lineNumber));
            }

            additionalInput.reset(
                new WavReader(inputFilenames[inputNumber - 1])
            );
        }

        currentStream = converterRegistry.create(
            command.name,
            converterArguments,
            std::move(currentStream),
            std::move(additionalInput)
        );
    }
    WavWriter outputWriter(outputFilename);

    int16_t sample;

    while (currentStream->readSample(sample)) {
        outputWriter.writeSample(sample);
    }

    outputWriter.finish();
}