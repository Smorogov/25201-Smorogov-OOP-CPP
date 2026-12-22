#include "WavReader.h"
#include "Exceptions.h"

#include <string>

using std::ifstream;
using std::string;
using std::uint16_t;
using std::uint32_t;
using std::streamsize;
using std::ios;
using std::streamoff;
using std::streampos;
using std::int32_t;
using std::uint64_t;

namespace {
    void readBytes(ifstream& file, char* buffer, streamsize size) {
        file.read(buffer, size);

        if (file.gcount() != size) {
            throw WavFormatException("Unexpected end of WAV file");
        }
    }

    string readFourCC(ifstream& file) {
        char buffer[4];

        readBytes(file, buffer, 4);

        return string(buffer, 4);
    }

    uint16_t readUInt16(ifstream& file) {
        unsigned char bytes[2];

        readBytes(file, reinterpret_cast<char*>(bytes), 2);

        return static_cast<uint16_t>(
            static_cast<uint16_t>(bytes[0]) |
            (static_cast<uint16_t>(bytes[1]) << 8)
        );
    }

    uint32_t readUInt32(ifstream& file) {
        unsigned char bytes[4];

        readBytes(file, reinterpret_cast<char*>(bytes), 4);

        return static_cast<uint32_t>(bytes[0]) |
               (static_cast<uint32_t>(bytes[1]) << 8) |
               (static_cast<uint32_t>(bytes[2]) << 16) |
               (static_cast<uint32_t>(bytes[3]) << 24);
    }

    void skipBytes(ifstream& file, uint32_t size) {
        file.seekg(size, ios::cur);

        if (!file) {
            throw WavFormatException("Cannot skip WAV chunk");
        }
    }
}

WavReader::WavReader(const string& filename)
    : inputFile(filename, ios::binary), remainingDataBytes(0) {
    if (!inputFile.is_open()) {
        throw FileException("Cannot open WAV file: " + filename);
    }
    readHeader();
}
void WavReader::readHeader() {
    if (readFourCC(inputFile) != "RIFF") {
        throw WavFormatException("Invalid RIFF identifier");
    }
    const uint32_t riffSize = readUInt32(inputFile);
    if (readFourCC(inputFile) != "WAVE" || riffSize < 4) {
        throw WavFormatException("Invalid WAVE header");
    }
    inputFile.seekg(0, ios::end);
    const streamoff fileSize = inputFile.tellg();
    if (fileSize < 12 ||
        static_cast<uint64_t>(fileSize) <
        static_cast<uint64_t>(riffSize) + 8) {
        throw WavFormatException("Invalid RIFF size");
    }
    inputFile.seekg(12, ios::beg);
    if (!inputFile) {
        throw WavFormatException("Cannot seek to WAV chunks");
    }
    uint32_t remainingRiffBytes = riffSize - 4;
    bool formatFound = false;
    bool dataFound = false;
    uint32_t dataSize = 0;
    streampos dataPosition = streampos(-1);
    while (remainingRiffBytes >= 8 && !(formatFound && dataFound)) {
        const string chunkId = readFourCC(inputFile);
        const uint32_t chunkSize = readUInt32(inputFile);
        remainingRiffBytes -= 8;
        const uint32_t paddingSize = chunkSize % 2;
        if (chunkSize > remainingRiffBytes ||
            paddingSize > remainingRiffBytes - chunkSize) {
            throw WavFormatException("Invalid WAV chunk size");
        }
        if (chunkId == "fmt ") {
            if (chunkSize < 16) {
                throw WavFormatException("Invalid fmt chunk");
            }

            const uint16_t audioFormat = readUInt16(inputFile);
            const uint16_t numChannels = readUInt16(inputFile);
            const uint32_t sampleRate = readUInt32(inputFile);
            const uint32_t byteRate = readUInt32(inputFile);
            const uint16_t blockAlign = readUInt16(inputFile);
            const uint16_t bitsPerSample = readUInt16(inputFile);

            if (audioFormat != 1 ||
                numChannels != 1 ||
                sampleRate != 44100 ||
                byteRate != 88200 ||
                blockAlign != 2 ||
                bitsPerSample != 16) {
                throw WavFormatException("Unsupported WAV format");
            }
            formatFound = true;
            skipBytes(inputFile, chunkSize - 16);
        } else {
            if (chunkId == "data" && !dataFound) {
                dataPosition = inputFile.tellg();
                if (dataPosition == streampos(-1) ||
                    chunkSize % 2 != 0) {
                    throw WavFormatException("Invalid audio data");
                }
                dataSize = chunkSize;
                dataFound = true;
            }
            skipBytes(inputFile, chunkSize);
        }
        skipBytes(inputFile, paddingSize);
        remainingRiffBytes -= chunkSize + paddingSize;
    }

    if (!formatFound || !dataFound) {
        throw WavFormatException("Missing fmt or data chunk");
    }
    inputFile.seekg(dataPosition);
    if (!inputFile) {
        throw WavFormatException("Cannot seek to audio data");
    }
    remainingDataBytes = dataSize;
}



bool WavReader::readSample(int16_t& sample) {
    if (remainingDataBytes == 0) {
        return false;
    }
    int32_t value = readUInt16(inputFile);
    if (value >= 32768) {
        value -= 65536;
    }
    sample = static_cast<int16_t>(value);
    remainingDataBytes -= 2;
    return true;
}
