// Writes output.json, which Python later saves to the database: one entry per building with its results.
//
// It gathers the results of every building itself and writes them with the field names and in the order
// of the design doc: id, z_ground, roof (vertices, faces, pv) and pv_energy. For now it writes only the
// ground height from the Building class. Later it also takes the roof from RoofReconstructor and counts the
// energy of every roof face from its area, the panel power and the PVGIS table. Until the roof is
// calculated, every building is written with an empty roof and zero energy, the same way the design doc
// writes a building without roof points.
// The file is written only after all buildings are ready, so a failure never leaves half a file.
//
// Design doc: 2.3 (output.json fields); 2.4 (nlohmann/json); 2.5 (building without roof points).

#pragma once

#include <string>
#include <vector>

#include <nlohmann/json_fwd.hpp>

#include "data_structure/data_structures.hpp"

namespace pvcompute {

// Writer of the output.json file.
class OutputWriter {
public:
    // Remembers the path of the output.json file to write.
    explicit OutputWriter(std::string path);

    // Writes the results of all buildings to the file, in the order of the list; throws std::runtime_error when the file cannot be written.
    void write(const std::vector<Building>& buildings) const;

private:
    // Returns the output.json entry of one building with its results.
    static nlohmann::ordered_json toJson(const Building& building);

    std::string path_;
};

}  // namespace pvcompute
