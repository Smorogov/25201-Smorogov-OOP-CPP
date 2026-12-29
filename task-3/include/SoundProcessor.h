#pragma once

#include "ConverterFactory.h"

#include <iosfwd>
#include <string>
#include <vector>

using std::ostream;
using std::string;
using std::vector;

class SoundProcessor {
public:
    void run(const string& configFilename,
             const string& outputFilename,
             const vector<string>& inputFilenames) const;

    void printHelp(ostream& output) const;

private:
    ConverterRegistry converterRegistry;
};