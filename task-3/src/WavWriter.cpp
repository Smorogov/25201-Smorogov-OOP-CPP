#include "WavWriter.h"
#include "Exceptions.h"

#include <limits>
#include <vector>

using std::ios;
using std::ofstream;
using std::string;
using std::int16_t;
using std::uint16_t;
using std::uint32_t;
using std::streamsize;
using std::numeric_limits;

namespace {
    void writeBytes(ofstream& file, const unsigned char* bytes, const streamsize size) {
        file.write(reinterpret_cast<const char*>(bytes), size);
        if (!file) {
            throw FileException("Failed to write WAV file");
        }
    }

    void writeFourCC(ofstream& file, const char* value) {
        file.write(value, 4);
        if (!file) {
            throw FileException("Failed to write WAV identifier");
        }
    }

    void writeUInt16(ofstream& file, const uint16_t value) {
        unsigned char bytes[2] = {
            static_cast<unsigned char>(value & 0xFF),
            static_cast<unsigned char>((value >> 8) & 0xFF)
        };
        writeBytes(file, bytes, 2);
    }

    void writeUInt32(ofstream& file, const uint32_t value) {
        unsigned char bytes[4] = {
            static_cast<unsigned char>(value & 0xFF),
            static_cast<unsigned char>((value >> 8) & 0xFF),
            static_cast<unsigned char>((value >> 16) & 0xFF),
            static_cast<unsigned char>((value >> 24) & 0xFF)
        };
        writeBytes(file, bytes, 4);
    }
}

WavWriter::WavWriter(const string& filename)
    : outputFile_(filename, ios::binary | ios::out | ios::trunc),
      dataSize_(0),
      finished_(false) {
    if (!outputFile_.is_open()) {
        throw FileException("Cannot create WAV file: " + filename);
    }
    writeHeader(0);
}

void WavWriter::writeHeader(const uint32_t audioDataSize) {
    if (audioDataSize > numeric_limits<uint32_t>::max() - 36) {
        throw FileException("WAV file is too large");
    }
    writeFourCC(outputFile_, "RIFF");
    writeUInt32(outputFile_, 36 + audioDataSize);
    writeFourCC(outputFile_, "WAVE");
    writeFourCC(outputFile_, "fmt ");
    writeUInt32(outputFile_, 16);
    writeUInt16(outputFile_, 1);
    writeUInt16(outputFile_, 1);
    writeUInt32(outputFile_, 44100);
    writeUInt32(outputFile_, 88200);
    writeUInt16(outputFile_, 2);
    writeUInt16(outputFile_, 16);
    writeFourCC(outputFile_, "data");
    writeUInt32(outputFile_, audioDataSize);
}

void WavWriter::writeStream(const AudioStream& stream) {
    const std::vector<int16_t>& samples = stream.samples();
    for (std::vector<int16_t>::const_iterator it = samples.begin();
         it != samples.end(); ++it) {
        writeSample(*it);
    }
}

void WavWriter::writeSample(const int16_t sample) {
    if (finished_) {
        throw FileException("Cannot write to finished WAV file");
    }
    if (dataSize_ > numeric_limits<uint32_t>::max() - 38) {
        throw FileException("WAV file is too large");
    }
    writeUInt16(outputFile_, static_cast<uint16_t>(sample));
    dataSize_ += 2;
}

void WavWriter::finish() {
    if (finished_) {
        return;
    }
    outputFile_.seekp(0, ios::beg);
    if (!outputFile_) {
        throw FileException("Cannot update WAV header");
    }
    writeHeader(dataSize_);
    outputFile_.close();
    if (outputFile_.fail()) {
        throw FileException("Cannot close WAV file");
    }
    finished_ = true;
}