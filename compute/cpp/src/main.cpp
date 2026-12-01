// Start of the C++ part: reads input.json and writes output.json, both given on the command line.
//
// For now every building in output.json gets its ID and ground height, with an empty roof and zero energy.
// The roof and the solar potential are added one by one in OutputWriter, which gathers the results.
//
// The data files are not in git: every area has its own folder compute/data/<area>/ with the input.json
// written by Python and the output.json written by this program next to it. The paths are arguments and
// not fixed in the code, because on the server the data lies in another place. Run from compute
// (the folder of output.json must already exist):
//   cpp\build\pvcompute.exe data\osowa\input.json data\osowa\output.json
// It prints nothing when it succeeds. When something is wrong (wrong arguments, no input file, a missing
// field, output.json cannot be written) it prints the reason and ends with exit code 1.
//
// Design doc: 2.1 (C++ reads input.json and writes output.json); 2.5 (the C++ part); 5.2 (input.json and
// output.json lie on the disk, not in the code).

#include <exception>
#include <iostream>

#include "input_json_reader/input_parser.hpp"
#include "output_json_writer/output_writer.hpp"

// Reads the input.json given as the first argument and writes output.json to the second; returns 0 on success, 1 with the reason on stderr when not.
int main(int argc, char* argv[]) {
    if (argc != 3) {
        std::cerr << "usage: pvcompute <input.json> <output.json>\n";
        return 1;
    }
    try {
        const pvcompute::InputData input = pvcompute::InputParser(argv[1]).parse();
        pvcompute::OutputWriter(argv[2]).write(input.buildings());
    } catch (const std::exception& error) {
        std::cerr << "error: " << error.what() << "\n";
        return 1;
    }
    return 0;
}
