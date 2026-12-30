#pragma once

#include <string>
using std::string;

class Operations {
public:
    virtual ~Operations() = default;
    virtual void tick(int iterations) = 0;
    virtual void dump(const string& filename) const = 0;
};