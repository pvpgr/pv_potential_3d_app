# Build file of the C++ part: compiles the code in src/ into the program pvcompute, which reads input.json
# and writes output.json.
#
# The only library is nlohmann/json; install it once together with the compiler and CMake:
#   Windows (MSYS2 UCRT64): pacman -S mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-cmake mingw-w64-ucrt-x86_64-nlohmann-json
#   Linux (Debian/Ubuntu):  apt install g++ cmake nlohmann-json3-dev
# Build from compute/cpp (on Linux leave out -G and -D; on Windows -D makes sure MSYS2 g++ is used and
# not another compiler found first, e.g. LLVM clang++, which uses Visual Studio headers):
#   cmake -S . -B build -G "MinGW Makefiles" -DCMAKE_CXX_COMPILER=g++
#   cmake --build build
# Every new .cpp file has to be added to the list below. Includes of our own headers are written as paths
# from src/, e.g. "data_structure/building.hpp". build/compile_commands.json tells the editor how the
# files are compiled, so it finds the headers too.
#
# Design doc: 2.2 (works on Windows and Linux); 2.4 (nlohmann/json).

cmake_minimum_required(VERSION 3.16)
project(pvcompute LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

find_package(nlohmann_json 3 REQUIRED)

add_executable(pvcompute
    src/main.cpp
    src/data_structure/building.cpp
    src/data_structure/input_data.cpp
    src/data_structure/pvgis_table.cpp
    src/input_json_reader/input_parser.cpp
    src/output_json_writer/output_writer.cpp
)
target_include_directories(pvcompute PRIVATE src)
target_link_libraries(pvcompute PRIVATE nlohmann_json::nlohmann_json)
