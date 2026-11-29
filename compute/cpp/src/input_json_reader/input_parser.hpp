// Reads input.json written by the Python part and turns it into C++ objects: the PVGIS table and the buildings.
//
// This is the only class that knows the field names of input.json; the rest of the program works on
// InputData, PvgisTable and Building. The whole file is read at once, because the design doc keeps the
// table and all buildings in one file. pvgis.lat and pvgis.lon are not read, because no calculation step
// needs them. A missing field or a value of the wrong type stops the program with the nlohmann/json error,
// which names that field.
//
// Design doc: 2.1 (C++ only reads and writes files); 2.3 (input.json fields); 2.4 (nlohmann/json).

#pragma once

#include <string>
#include <vector>

#include <nlohmann/json_fwd.hpp>

#include "data_structure/input_data.hpp"

namespace pvcompute {

// Reader of the input.json file.
class InputParser {
public:
    // Remembers the path of the input.json file to read.
    explicit InputParser(std::string path);

    // Reads the whole file and returns its PVGIS table and buildings; throws std::runtime_error when the file cannot be opened.
    InputData parse() const;

private:
    // Turns the "pvgis" object into the PVGIS table.
    static PvgisTable toPvgisTable(const nlohmann::json& jsonPvgis);
    // Turns one element of the "buildings" list into a building.
    static Building toBuilding(const nlohmann::json& jsonBuilding);
    // Turns a list of [x, y] pairs into outline corners.
    static std::vector<Point2> toCorners(const nlohmann::json& jsonCorners);
    // Turns a list of [x, y, z] triples into points.
    static std::vector<Point3> toPoints(const nlohmann::json& jsonPoints);

    std::string path_;
};

}  // namespace pvcompute
