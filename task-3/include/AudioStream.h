#pragma once

#include <cstddef>
#include <cstdint>
#include <utility>
#include <vector>

using std::int16_t;
using std::size_t;
using std::vector;

class AudioStream {
public:
    typedef int16_t Sample;
    explicit AudioStream(vector<Sample>&& samples)
        : samples_(std::move(samples)) {
    }
    const vector<Sample>& samples() const {
        return samples_;
    }
    size_t size() const {
        return samples_.size();
    }
    bool empty() const {
        return samples_.empty();
    }
private:
    vector<Sample> samples_;
};
