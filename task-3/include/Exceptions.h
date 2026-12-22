#pragma once

#include <stdexcept>
#include <string>

enum ExitCode {
    COMMAND_LINE_ERROR = 1,
    FILE_ERROR = 2,
    WAV_FORMAT_ERROR = 3,
    CONFIG_ERROR = 4,
    CONVERTER_ERROR = 5
};

class AppException : public std::runtime_error {
public:
    AppException(const std::string& message, int exitCode)
        : std::runtime_error(message), exitCode(exitCode) {}

    int getExitCode() const {
        return exitCode;
    }

private:
    int exitCode;
};

class CommandLineException : public AppException {
public:
    explicit CommandLineException(const std::string& message)
        : AppException(message, COMMAND_LINE_ERROR) {}
};

class FileException : public AppException {
public:
    explicit FileException(const std::string& message)
        : AppException(message, FILE_ERROR) {}
};

class WavFormatException : public AppException {
public:
    explicit WavFormatException(const std::string& message)
        : AppException(message, WAV_FORMAT_ERROR) {}
};

class ConfigException : public AppException {
public:
    explicit ConfigException(const std::string& message)
        : AppException(message, CONFIG_ERROR) {}
};

class ConverterException : public AppException {
public:
    explicit ConverterException(const std::string& message)
        : AppException(message, CONVERTER_ERROR) {}
};

