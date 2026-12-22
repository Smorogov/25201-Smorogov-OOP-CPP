#pragma once

#include "Converter.h"
#include <cstdint>
#include <memory>

using std::uint64_t;
using std::unique_ptr;

class MuteConverter : public Converter {
public:
    MuteConverter(unique_ptr<AudioStream> input,
                  uint64_t startSample,
                  uint64_t endSample);

    bool readSample(std::int16_t& sample) override;

private:
    uint64_t startSample;
    uint64_t endSample;
    uint64_t currentSample;
};