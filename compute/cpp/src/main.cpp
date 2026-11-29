// Start of the C++ part: takes the path of input.json from the command line and reads the file.
//
// For now the program only reads input.json (the PVGIS table and the buildings); the calculation steps
// and writing output.json will be added here one by one. Run from compute/cpp:
//   build\pvcompute.exe ..\examples\input.json
// It prints nothing when the file was read. When something is wrong (no argument, no file, a missing field)
// it prints the reason and ends with exit code 1.
//
// Design doc: 2.1 (C++ reads the input.json written by Python); 2.5 (the C++ part).

#include <exception>
#include <iostream>

#include "input_json_reader/input_parser.hpp"

// Reads the input.json given as the only argument; returns 0 when it was read, 1 with the reason on stderr when not.
int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "usage: pvcompute <input.json>\n";
        return 1;
    }
    try {
        pvcompute::InputParser(argv[1]).parse();
    } catch (const std::exception& error) {
        std::cerr << "error: " << error.what() << "\n";
        return 1;
    }
    return 0;
}
