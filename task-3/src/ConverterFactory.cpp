#include "ConverterFactory.h"
#include "MuteConverter.h"
#include "MixConverter.h"
#include "VolumeConverter.h"
#include "Exceptions.h"

#include <cstdint>
#include <limits>
#include <utility>

using std::uint64_t;
using std::string;
using std::unique_ptr;
using std::vector;
using std::numeric_limits;
using std::int32_t;

namespace {
    class MuteFactory : public ConverterFactory {
    public:
        string getName() const override{
            return "mute";
        }
        string getDescription() const override {
            return "Mute an interval of audio";
        }
        string getSyntax() const override{
            return "mute <start> <end>";
        }
        unique_ptr<Converter> create(
            const vector<string>& arguments,
            unique_ptr<AudioStream> input,
            unique_ptr<AudioStream>) const override{

            if (arguments.size() != 2) {
                throw ConverterException("Mute requires two arguments");
            }
            uint64_t startSeconds = std::stoull(arguments[0]);
            uint64_t endSeconds = std::stoull(arguments[1]);
            if (startSeconds > endSeconds) {
                throw ConverterException("Invalid mute interval");
            }

            const uint64_t sampleRate = 44100;

            if (startSeconds > numeric_limits<uint64_t>::max() / sampleRate ||
                endSeconds > numeric_limits<uint64_t>::max() / sampleRate) {
                throw ConverterException("Mute interval is too large");
                }

            uint64_t startSample = startSeconds * sampleRate;
            uint64_t endSample = endSeconds * sampleRate;

            return unique_ptr<Converter>(
                new MuteConverter(
                    std::move(input),
                    startSample,
                    endSample
                )
            );
        }
    };
    class MixFactory : public ConverterFactory {
    public:
        string getName() const override{
            return "mix";
        }

        string getDescription() const override{
            return "Mix an additional audio stream into the main stream";
        }

        string getSyntax() const override{
            return "mix $<input> [insert_time]";
        }
        unique_ptr<Converter> create(
            const vector<string>& arguments,
            unique_ptr<AudioStream> input,
            unique_ptr<AudioStream> additionalInput) const override{
            if (!input || !additionalInput) {
                throw ConverterException("Mix requires two input streams");
            }
            if (arguments.size() > 1) {
                throw ConverterException("Mix accepts only one time argument");
            }
            uint64_t insertSeconds = 0;
            if (!arguments.empty()) {
                insertSeconds = std::stoull(arguments[0]);
            }
            const uint64_t sampleRate = 44100;
            if (insertSeconds > numeric_limits<uint64_t>::max() / sampleRate) {
                throw ConverterException("Mix insert time is too large");
            }
            uint64_t insertSample = insertSeconds * sampleRate;
            return unique_ptr<Converter>(
                new MixConverter(
                    std::move(input),
                    std::move(additionalInput),
                    insertSample
                )
            );
        }
    };

    class VolumeFactory : public ConverterFactory {
    public:
        string getName() const override{
            return "volume";
        }
        string getDescription() const override{
            return "Change audio volume";
        }
        string getSyntax() const override{
            return "volume <percent>";
        }
        unique_ptr<Converter> create(
            const vector<string>& arguments,
            unique_ptr<AudioStream> input,
            unique_ptr<AudioStream>) const override{
            if (!input) {
                throw ConverterException("Volume requires an input stream");
            }
            if (arguments.size() != 1) {
                throw ConverterException("Volume requires one argument");
            }
            uint64_t volumeValue = std::stoull(arguments[0]);
            if (volumeValue > numeric_limits<int32_t>::max()) {
                throw ConverterException("Volume value is too large");
            }
            int32_t volumePercent = static_cast<int32_t>(volumeValue);
            return unique_ptr<Converter>(
                new VolumeConverter(
                    std::move(input),
                    volumePercent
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
unique_ptr<Converter> ConverterRegistry::create(
    const string& name,
    const vector<string>& arguments,
    unique_ptr<AudioStream> input,
    unique_ptr<AudioStream> additionalInput) const {
    for (const auto& factory : factories) {
        if (factory->getName() == name) {
            return factory->create(
                arguments,
                std::move(input),
                std::move(additionalInput)
            );
        }
    }
    throw ConverterException("Unknown converter: " + name);
}

void ConverterRegistry::printHelp(ostream& output) const {
    output << "Available converters:\n";

    for (const auto& factory : factories) {
        output << "\n" << factory->getName() << "\n";
        output << "  " << factory->getDescription() << "\n";
        output << "  Syntax: " << factory->getSyntax() << "\n";
    }
}