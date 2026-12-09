#include "WavWriter.h"
#include "Exceptions.h"

#include <limits>

using std::ios;
using std::uint16_t;
using std::uint32_t;
using std::streamsize;
using std::numeric_limits;

namespace {
    void writeBytes(ofstream& file, const unsigned char* bytes, streamsize size) {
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

    void writeUInt16(ofstream& file, uint16_t value) {
        unsigned char bytes[2] = {
            static_cast<unsigned char>(value & 0xFF),
            static_cast<unsigned char>((value >> 8) & 0xFF)
        };
        writeBytes(file, bytes, 2);
    }

    void writeUInt32(ofstream& file, uint32_t value) {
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
    : outputFile(filename, ios::binary | ios::out | ios::trunc),
      dataSize(0),
      finished(false) {
    if (!outputFile.is_open()) {
        throw FileException("Cannot create WAV file: " + filename);
    }
    writeHeader(0);
}

void WavWriter::writeHeader(uint32_t audioDataSize) {
    if (audioDataSize > numeric_limits<uint32_t>::max() - 36) {
        throw FileException("WAV file is too large");
    }
    writeFourCC(outputFile, "RIFF");
    writeUInt32(outputFile, 36 + audioDataSize);
    writeFourCC(outputFile, "WAVE");
    writeFourCC(outputFile, "fmt ");
    writeUInt32(outputFile, 16);
    writeUInt16(outputFile, 1);
    writeUInt16(outputFile, 1);
    writeUInt32(outputFile, 44100);
    writeUInt32(outputFile, 88200);
    writeUInt16(outputFile, 2);
    writeUInt16(outputFile, 16);
    writeFourCC(outputFile, "data");
    writeUInt32(outputFile, audioDataSize);
}

void WavWriter::writeSample(int16_t sample) {
    if (finished) {
        throw FileException("Cannot write to finished WAV file");
    }
    if (dataSize > numeric_limits<uint32_t>::max() - 38) {
        throw FileException("WAV file is too large");
    }
    writeUInt16(outputFile, static_cast<uint16_t>(sample));
    dataSize += 2;
}

void WavWriter::finish() {
    if (finished) {
        return;
    }
    outputFile.seekp(0, ios::beg);
    if (!outputFile) {
        throw FileException("Cannot update WAV header");
    }
    writeHeader(dataSize);
    outputFile.close();
    if (outputFile.fail()) {
        throw FileException("Cannot close WAV file");
    }
    finished = true;
}