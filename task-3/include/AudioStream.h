#pragma once

#include <cstdint>

class AudioStream {
public:
    virtual ~AudioStream() {}
    virtual bool readSample(std::int16_t& sample) = 0;
};