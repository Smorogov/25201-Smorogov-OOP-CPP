#include "Converter.h"
#include <utility>

using std::unique_ptr;

Converter::Converter(unique_ptr<AudioStream> input)
    : input(std::move(input)) {
}
