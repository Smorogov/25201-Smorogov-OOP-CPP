#pragma once

#include "Converter.h"

#include <cstdint>
#include <memory>

using std::int32_t;
using std::int16_t;
using std::unique_ptr;


class VolumeConverter : public Converter {
public:
    VolumeConverter(unique_ptr<AudioStream> input, int32_t volumePercent);

    bool readSample(std::int16_t& sample) override;

private:
    int32_t volumePercent;
};