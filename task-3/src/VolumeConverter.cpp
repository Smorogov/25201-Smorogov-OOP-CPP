#include "VolumeConverter.h"

#include <limits>
#include <utility>

using std::int64_t;
using std::numeric_limits;

VolumeConverter::VolumeConverter(unique_ptr<AudioStream> input, int32_t volumePercent)
    : Converter(std::move(input)),
      volumePercent(volumePercent) {
}

bool VolumeConverter::readSample(int16_t& sample) {
    if (!input->readSample(sample)) {
        return false;
    }
    int64_t scaledValue = static_cast<int64_t>(sample) * volumePercent / 100;
    if (scaledValue > numeric_limits<int16_t>::max()) {
        scaledValue = numeric_limits<int16_t>::max();
    } else if (scaledValue < numeric_limits<int16_t>::min()) {
        scaledValue = numeric_limits<int16_t>::min();
    }
    sample = static_cast<int16_t>(scaledValue);
    return true;

}
