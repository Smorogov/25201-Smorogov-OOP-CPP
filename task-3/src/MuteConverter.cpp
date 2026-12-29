#include "MuteConverter.h"
#include "Exceptions.h"

#include <cstdint>
#include <vector>
#include <utility>

using std::int16_t;
using std::uint64_t;
using std::vector;

AudioStream MuteConverter::handle(
    const AudioStream& stream,
    const ConverterParameters& parameters
) const {
    const MuteParameters* muteParameters =
        dynamic_cast<const MuteParameters*>(&parameters);
    if (muteParameters == nullptr) {
        throw ConverterException("MuteConverter received incompatible parameters");
    }

    vector<int16_t> result = stream.samples();
    const uint64_t startSample = muteParameters->startSample();
    const uint64_t endSample = muteParameters->endSample();

    for (uint64_t i = startSample; i < endSample && i < result.size(); ++i) {
        result[static_cast<vector<int16_t>::size_type>(i)] = 0;
    }

    return AudioStream(std::move(result));
}
