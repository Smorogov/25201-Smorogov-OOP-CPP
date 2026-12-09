#include "MixConverter.h"

#include <utility>

using std::int32_t;

MixConverter::MixConverter(unique_ptr<AudioStream> input,
    unique_ptr<AudioStream> additionalInput,
    uint64_t insertSample)
    : Converter(std::move(input)),
      additionalInput(std::move(additionalInput)),
      insertSample(insertSample),
      currentSample(0),
      additionalEnded(false) {
}

bool MixConverter::readSample(int16_t& sample) {
    if (!input->readSample(sample)) {
        return false;
    }
    if (currentSample >= insertSample && !additionalEnded) {
        int16_t additionalSample;
        if (additionalInput->readSample(additionalSample)) {
            int32_t mixedValue = static_cast<int32_t>(sample) + additionalSample;
            sample = static_cast<int16_t>(mixedValue / 2);
        } else {
            additionalEnded = true;
        }
    }
    ++currentSample;
    return true;
}

