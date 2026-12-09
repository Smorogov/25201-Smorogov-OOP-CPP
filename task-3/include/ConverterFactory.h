#pragma once

#include "Converter.h"

#include <memory>
#include <ostream>
#include <string>
#include <vector>

using std::ostream;
using std::string;
using std::unique_ptr;
using std::vector;

class ConverterFactory {
public:
    virtual ~ConverterFactory() {}

    virtual string getName() const = 0;
    virtual string getDescription() const = 0;
    virtual string getSyntax() const = 0;

    virtual unique_ptr<Converter> create(
        const vector<string>& arguments,
        unique_ptr<AudioStream> input,
        unique_ptr<AudioStream> additionalInput) const = 0;
};

class ConverterRegistry {
public:
    ConverterRegistry();
    unique_ptr<Converter> create(
        const string& name,
        const vector<string>& arguments,
        unique_ptr<AudioStream> input,
        unique_ptr<AudioStream> additionalInput) const;
    void printHelp(ostream& output) const;

private:
    vector<unique_ptr<ConverterFactory> > factories;
};


