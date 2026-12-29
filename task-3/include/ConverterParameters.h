#pragma once

#include "AudioStream.h"

#include <cstdint>

using std::int32_t;
using std::uint64_t;

class ConverterParameters {
public:
    virtual ~ConverterParameters() = default;
};

class MuteParameters : public ConverterParameters {
public:
    MuteParameters(const uint64_t startSample,
                   const uint64_t endSample)
        : startSample_(startSample), endSample_(endSample) {
    }
    uint64_t startSample() const {
        return startSample_;
    }
    uint64_t endSample() const {
        return endSample_;
    }
private:
    uint64_t startSample_;
    uint64_t endSample_;
};

class MixParameters : public ConverterParameters {
public:
    MixParameters(const AudioStream& additionalInput,
                  const uint64_t insertSample)
        : additionalInput_(additionalInput), insertSample_(insertSample) {
    }
    const AudioStream& additionalInput() const {
        return additionalInput_;
    }
    uint64_t insertSample() const {
        return insertSample_;
    }
private:
    const AudioStream& additionalInput_;
    uint64_t insertSample_;
};

class VolumeParameters : public ConverterParameters {
public:
    explicit VolumeParameters(const int32_t volumePercent)
        : volumePercent_(volumePercent) {
    }
    int32_t volumePercent() const {
        return volumePercent_;
    }
private:
    int32_t volumePercent_;
};
