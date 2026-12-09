cmake_minimum_required(VERSION 3.12)

project(SoundProcessor)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(sound_processor
    src/main.cpp
    src/WavReader.cpp
    src/WavWriter.cpp
    src/Converter.cpp
    src/MuteConverter.cpp
    src/MixConverter.cpp
    src/VolumeConverter.cpp
    src/ConverterFactory.cpp
    src/ConfigParser.cpp
    src/SoundProcessor.cpp
)

target_include_directories(sound_processor PRIVATE include)

if(MSVC)
    target_compile_options(sound_processor PRIVATE /W4)
else()
    target_compile_options(sound_processor PRIVATE -Wall -Wextra -Wpedantic)
endif()
