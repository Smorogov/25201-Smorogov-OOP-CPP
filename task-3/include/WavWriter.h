
#pragma once

#include <cstdint>
#include <fstream>
#include <string>

using std::ofstream;
using std::string;
using std::int16_t;
using std::uint32_t;

class WavWriter {
public:
    explicit WavWriter(const string& filename);

    WavWriter(const WavWriter&) = delete;
    WavWriter& operator=(const WavWriter&) = delete;

    void writeSample(int16_t sample);
    void finish();

private:
    ofstream outputFile;
    uint32_t dataSize;
    bool finished;

    void writeHeader(uint32_t audioDataSize);
};
