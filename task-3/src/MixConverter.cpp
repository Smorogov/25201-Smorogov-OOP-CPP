#include "MixConverter.h"
#include "Exceptions.h"

#include <cstdint>
#include <vector>
#include <utility>

using std::int16_t;
using std::int32_t;
using std::uint64_t;
using std::vector;

AudioStream MixConverter::handle(
    const AudioStream& stream,
    const ConverterParameters& parameters
) const {
    const MixParameters* mixParameters =
        dynamic_cast<const MixParameters*>(&parameters);

    if (mixParameters == nullptr) {
        throw ConverterException("MixConverter received incorrect parameters.");
    }

    vector<int16_t> result = stream.samples();
    const vector<int16_t>& additionalSamples =
        mixParameters->additionalInput().samples();
    const uint64_t insertSample = mixParameters->insertSample();

    if (insertSample < result.size()) {
        uint64_t mainIndex = insertSample;
        std::size_t additionalIndex = 0;

        while (mainIndex < result.size() && additionalIndex < additionalSamples.size()) {
            const int32_t mixedValue =
                static_cast<int32_t>(result[static_cast<std::size_t>(mainIndex)]) +
                static_cast<int32_t>(additionalSamples[additionalIndex]);

            result[static_cast<std::size_t>(mainIndex)] =
                static_cast<int16_t>(mixedValue / 2);

            ++mainIndex;
            ++additionalIndex;
        }
    }

    return AudioStream(std::move(result));
}
