#pragma once

#include "Converter.h"

class VolumeConverter : public Converter {
public:
    AudioStream handle(
        const AudioStream& stream,
        const ConverterParameters& parameters
    ) const override;
};
