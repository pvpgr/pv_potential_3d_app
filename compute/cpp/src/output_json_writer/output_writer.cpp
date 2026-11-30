// The OutputWriter class: builds the output.json content of every building and saves it, indented so the
// file can be read like the design doc example.
//
// Design doc: 2.3 (output.json fields); 2.4 (nlohmann/json).

#include "output_json_writer/output_writer.hpp"

#include <fstream>
#include <stdexcept>
#include <utility>

#include <nlohmann/json.hpp>

namespace pvcompute {

OutputWriter::OutputWriter(std::string path) : path_(std::move(path)) {}

void OutputWriter::write(const std::vector<Building>& buildings) const {
    nlohmann::ordered_json jsonBuildings = nlohmann::ordered_json::array();
    for (const Building& building : buildings) {
        jsonBuildings.push_back(toJson(building));
    }
    nlohmann::ordered_json document;
    document["buildings"] = jsonBuildings;

    std::ofstream file(path_);
    if (!file) {
        throw std::runtime_error("cannot write " + path_);
    }
    file << document.dump(2) << "\n";
}

nlohmann::ordered_json OutputWriter::toJson(const Building& building) {
    nlohmann::ordered_json jsonRoof;
    jsonRoof["vertices"] = nlohmann::ordered_json::array();
    jsonRoof["faces"] = nlohmann::ordered_json::array();
    jsonRoof["pv"] = nlohmann::ordered_json::array();

    nlohmann::ordered_json jsonBuilding;
    jsonBuilding["id"] = building.id();
    jsonBuilding["z_ground"] = building.calculateBaseGroundHeight(building.groundPoints());
    jsonBuilding["roof"] = jsonRoof;
    jsonBuilding["pv_energy"] = 0.0;
    return jsonBuilding;
}

}  // namespace pvcompute
