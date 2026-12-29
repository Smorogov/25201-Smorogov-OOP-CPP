#pragma once

#include "AudioStream.h"

#include <cstdint>
#include <fstream>
#include <string>

using std::int16_t;
using std::ofstream;
using std::string;
using std::uint32_t;

class WavWriter {
public:
    explicit WavWriter(const string& filename);

    WavWriter(const WavWriter&) = delete;
    WavWriter& operator=(const WavWriter&) = delete;

    void writeStream(const AudioStream& stream);
    void writeSample(const int16_t sample);
    void finish();

private:
    ofstream outputFile_;
    uint32_t dataSize_;
    bool finished_;

    void writeHeader(const uint32_t audioDataSize);
};
