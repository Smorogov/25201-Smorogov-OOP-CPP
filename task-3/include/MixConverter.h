#pragma once

#include "Converter.h"

class MixConverter : public Converter {
public:
    AudioStream handle(
        const AudioStream& stream,
        const ConverterParameters& parameters
    ) const override;
};
