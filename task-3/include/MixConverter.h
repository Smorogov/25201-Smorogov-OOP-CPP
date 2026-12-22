#pragma once

#include "Converter.h"

#include <cstdint>
#include <memory>

using std::uint64_t;
using std::unique_ptr;

class MixConverter : public Converter {
public:
    MixConverter(unique_ptr<AudioStream> input,
        unique_ptr<AudioStream> additionalInput,
        uint64_t insertSample = 0);

    bool readSample(std::int16_t& sample) override;

private:
    unique_ptr<AudioStream> additionalInput;
    uint64_t insertSample;
    uint64_t currentSample;
    bool additionalEnded;
};
