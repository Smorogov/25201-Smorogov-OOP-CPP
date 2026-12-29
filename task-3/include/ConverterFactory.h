#pragma once

#include "Converter.h"

#include <memory>
#include <ostream>
#include <string>
#include <utility>
#include <vector>

using std::ostream;
using std::string;
using std::unique_ptr;
using std::vector;

struct ConverterTask {
    unique_ptr<Converter> converter;
    unique_ptr<ConverterParameters> parameters;

    ConverterTask(unique_ptr<Converter> converterValue,
                  unique_ptr<ConverterParameters> parametersValue)
        : converter(std::move(converterValue)),
          parameters(std::move(parametersValue)) {
    }

    ConverterTask(ConverterTask&&) = default;
    ConverterTask& operator=(ConverterTask&&) = default;

    ConverterTask(const ConverterTask&) = delete;
    ConverterTask& operator=(const ConverterTask&) = delete;
};

class ConverterFactory {
public:
    virtual ~ConverterFactory() = default;

    virtual string getName() const = 0;
    virtual string getDescription() const = 0;
    virtual string getSyntax() const = 0;

    virtual ConverterTask create(
        const vector<string>& arguments,
        const AudioStream* additionalInput
    ) const = 0;
};

class ConverterRegistry {
public:
    ConverterRegistry();

    ConverterTask create(
        const string& name,
        const vector<string>& arguments,
        const AudioStream* additionalInput
    ) const;

    void printHelp(ostream& output) const;

private:
    vector<unique_ptr<ConverterFactory> > factories;
};
