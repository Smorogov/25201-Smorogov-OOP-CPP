#pragma once

#include "AudioStream.h"

#include <cstdint>
#include <fstream>
#include <string>

using std::ifstream;
using std::int16_t;
using std::string;
using std::uint32_t;

class WavReader {
public:
    explicit WavReader(const string& filename);

    AudioStream readAll();

private:
    ifstream inputFile_;
    uint32_t remainingDataBytes_;

    void readHeader();
    bool readSample(int16_t& sample);
};
