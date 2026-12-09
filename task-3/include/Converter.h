#pragma once

#include "AudioStream.h"
#include <memory>

using std::unique_ptr;

class Converter : public AudioStream {
public:
    virtual ~Converter() {}

protected:
    Converter(unique_ptr<AudioStream> input);

    unique_ptr<AudioStream> input;
};
