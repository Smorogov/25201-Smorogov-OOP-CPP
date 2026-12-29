#include "ConverterFactory.h"

#include "Exceptions.h"
#include "MixConverter.h"
#include "MuteConverter.h"
#include "VolumeConverter.h"

#include <cstdint>
#include <limits>
#include <memory>
#include <string>
#include <utility>
#include <vector>

using std::int32_t;
using std::uint64_t;
using std::numeric_limits;
using std::string;
using std::unique_ptr;
using std::vector;

namespace {
    const uint64_t SAMPLE_RATE = 44100;

    uint64_t parseUnsigned(const string& value, const string& parameterName) {
        if (value.empty() || value[0] == '-') {
            throw ConverterException("Invalid value for " + parameterName);
        }

        try {
            std::size_t parsedCharacters = 0;
            const unsigned long long parsed = std::stoull(value, &parsedCharacters);
            if (parsedCharacters != value.size()) {
                throw ConverterException("Invalid value for " + parameterName);
            }
            return static_cast<uint64_t>(parsed);
        } catch (const ConverterException&) {
            throw;
        } catch (const std::exception&) {
            throw ConverterException("Invalid or too large value for " + parameterName);
        }
    }

    uint64_t secondsToSamples(const uint64_t seconds, const string& parameterName) {
        if (seconds > numeric_limits<uint64_t>::max() / SAMPLE_RATE) {
            throw ConverterException(parameterName + " is too large");
        }
        return seconds * SAMPLE_RATE;
    }

    class MuteFactory : public ConverterFactory {
    public:
        string getName() const override {
            return "mute";
        }

        string getDescription() const override {
            return "Mute an interval of audio";
        }

        string getSyntax() const override {
            return "mute <start> <end>";
        }

        ConverterTask create(
            const vector<string>& arguments,
            const AudioStream*) const override {
            if (arguments.size() != 2) {
                throw ConverterException("Mute requires two arguments");
            }

            const uint64_t startSeconds = parseUnsigned(arguments[0], "mute start");
            const uint64_t endSeconds = parseUnsigned(arguments[1], "mute end");
            if (startSeconds > endSeconds) {
                throw ConverterException("Invalid mute interval");
            }

            const uint64_t startSample = secondsToSamples(startSeconds, "Mute start");
            const uint64_t endSample = secondsToSamples(endSeconds, "Mute end");

            return ConverterTask(
                unique_ptr<Converter>(new MuteConverter()),
                unique_ptr<ConverterParameters>(new MuteParameters(startSample, endSample))
            );
        }
    };

    class MixFactory : public ConverterFactory {
    public:
        string getName() const override {
            return "mix";
        }

        string getDescription() const override {
            return "Mix an additional audio stream into the main stream";
        }

        string getSyntax() const override {
            return "mix $<input> [insert_time]";
        }

        ConverterTask create(
            const vector<string>& arguments,
            const AudioStream* additionalInput) const override {
            if (additionalInput == nullptr) {
                throw ConverterException("Mix requires an additional input stream");
            }
            if (arguments.size() > 1) {
                throw ConverterException("Mix accepts only one time argument");
            }

            uint64_t insertSeconds = 0;
            if (!arguments.empty()) {
                insertSeconds = parseUnsigned(arguments[0], "mix insert time");
            }
            const uint64_t insertSample = secondsToSamples(insertSeconds, "Mix insert time");

            return ConverterTask(
                unique_ptr<Converter>(new MixConverter()),
                unique_ptr<ConverterParameters>(new MixParameters(*additionalInput, insertSample))
            );
        }
    };

    class VolumeFactory : public ConverterFactory {
    public:
        string getName() const override {
            return "volume";
        }

        string getDescription() const override {
            return "Change audio volume";
        }

        string getSyntax() const override {
            return "volume <percent>";
        }

        ConverterTask create(
            const vector<string>& arguments,
            const AudioStream*) const override {
            if (arguments.size() != 1) {
                throw ConverterException("Volume requires one argument");
            }

            const uint64_t volumeValue = parseUnsigned(arguments[0], "volume");
            if (volumeValue > static_cast<uint64_t>(numeric_limits<int32_t>::max())) {
                throw ConverterException("Volume value is too large");
            }

            return ConverterTask(
                unique_ptr<Converter>(new VolumeConverter()),
                unique_ptr<ConverterParameters>(
                    new VolumeParameters(static_cast<int32_t>(volumeValue))
                )
            );
        }
    };
}

ConverterRegistry::ConverterRegistry() {
    factories.push_back(unique_ptr<ConverterFactory>(new MuteFactory()));
    factories.push_back(unique_ptr<ConverterFactory>(new MixFactory()));
    factories.push_back(unique_ptr<ConverterFactory>(new VolumeFactory()));
}

ConverterTask ConverterRegistry::create(
    const string& name,
    const vector<string>& arguments,
    const AudioStream* additionalInput
) const {
    for (const auto& factory : factories) {
        if (factory->getName() == name) {
            return factory->create(arguments, additionalInput);
        }
    }

    throw ConverterException("Unknown converter: " + name);
}

void ConverterRegistry::printHelp(std::ostream& output) const {
    output << "Available converters:\n";

    for (const auto& factory : factories) {
        output << "\n" << factory->getName() << "\n";
        output << "  " << factory->getDescription() << "\n";
        output << "  Syntax: " << factory->getSyntax() << "\n";
    }
}
