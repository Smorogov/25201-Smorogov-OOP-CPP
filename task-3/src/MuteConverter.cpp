#include "MuteConverter.h"
#include <utility>

MuteConverter::MuteConverter(unique_ptr<AudioStream> input,
    uint64_t startSample,
    uint64_t endSample)
    : Converter(std::move(input)),
      startSample(startSample),
      endSample(endSample),
      currentSample(0) {
}

bool MuteConverter::readSample(int16_t& sample) {
    if (!input->readSample(sample)) {
        return false;
    }
    if (currentSample >= startSample && currentSample < endSample) {
        sample = 0;
    }
    ++currentSample;
    return true;
}