#pragma once

#include "AudioStream.h"
#include "ConverterParameters.h"

class Converter {
public:
    virtual ~Converter() = default;

    virtual AudioStream handle(
        const AudioStream& stream,
        const ConverterParameters& parameters
    ) const = 0;
};
