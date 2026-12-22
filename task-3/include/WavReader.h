#pragma once

#include "AudioStream.h"

#include <cstdint>
#include <fstream>
#include <string>

using std::uint32_t;
using std::int16_t;
using std::ifstream;
using std::string;

class WavReader : public AudioStream {
public:
    explicit WavReader(const string& filename);

    bool readSample(int16_t& sample) override; // переопределение виртуальной функции в этом классе 

private:
    ifstream inputFile;
    uint32_t remainingDataBytes;

    void readHeader();
};
