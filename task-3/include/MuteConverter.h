#pragma once

#include "Converter.h"

class MuteConverter : public Converter {
public:
    AudioStream handle(
        const AudioStream& stream,
        const ConverterParameters& parameters
    ) const override;
};
