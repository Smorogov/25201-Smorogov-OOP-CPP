#include "VolumeConverter.h"
#include "Exceptions.h"

#include <cstdint>
#include <limits>
#include <vector>
#include <utility>

using std::int16_t;
using std::int32_t;
using std::int64_t;
using std::numeric_limits;
using std::vector;

AudioStream VolumeConverter::handle(
    const AudioStream& stream,
    const ConverterParameters& parameters
) const {
    const VolumeParameters* volumeParameters =
        dynamic_cast<const VolumeParameters*>(&parameters);

    if (volumeParameters == nullptr) {
        throw ConverterException("VolumeConverter received incorrect parameters.");
    }

    vector<int16_t> result;
    result.reserve(stream.size());

    const int32_t volumePercent = volumeParameters->volumePercent();
    const vector<int16_t>& inputSamples = stream.samples();

    for (vector<int16_t>::const_iterator it = inputSamples.begin();
         it != inputSamples.end(); ++it) {
        int64_t scaledValue = static_cast<int64_t>(*it) * volumePercent / 100;

        if (scaledValue > numeric_limits<int16_t>::max()) {
            scaledValue = numeric_limits<int16_t>::max();
        } else if (scaledValue < numeric_limits<int16_t>::min()) {
            scaledValue = numeric_limits<int16_t>::min();
        }
        result.push_back(static_cast<int16_t>(scaledValue));
    }

    return AudioStream(std::move(result));
}
