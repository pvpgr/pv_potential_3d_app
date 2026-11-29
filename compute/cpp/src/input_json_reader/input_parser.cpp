// The InputParser class: opens input.json, parses it with nlohmann/json and copies every field into the
// PvgisTable and Building objects.
//
// Design doc: 2.3 (input.json fields); 2.4 (nlohmann/json).

#include "input_json_reader/input_parser.hpp"

#include <fstream>
#include <stdexcept>
#include <utility>

#include <nlohmann/json.hpp>

namespace pvcompute {

InputParser::InputParser(std::string path) : path_(std::move(path)) {}

InputData InputParser::parse() const {
    std::ifstream file(path_);
    if (!file) {
        throw std::runtime_error("cannot open " + path_);
    }
    const nlohmann::json document = nlohmann::json::parse(file);
    std::vector<Building> buildings;
    for (const nlohmann::json& jsonBuilding : document.at("buildings")) {
        buildings.push_back(toBuilding(jsonBuilding));
    }
    return InputData(toPvgisTable(document.at("pvgis")), std::move(buildings));
}

PvgisTable InputParser::toPvgisTable(const nlohmann::json& jsonPvgis) {
    return PvgisTable(jsonPvgis.at("slopes").get<std::vector<double>>(),
                      jsonPvgis.at("azimuths").get<std::vector<double>>(),
                      jsonPvgis.at("irradiation").get<std::vector<std::vector<double>>>(),
                      jsonPvgis.at("yield").get<std::vector<std::vector<double>>>());
}

Building InputParser::toBuilding(const nlohmann::json& jsonBuilding) {
    return Building(jsonBuilding.at("id").get<std::string>(), toCorners(jsonBuilding.at("footprint")),
                    toPoints(jsonBuilding.at("ground_points")), toPoints(jsonBuilding.at("roof_points")));
}

std::vector<Point2> InputParser::toCorners(const nlohmann::json& jsonCorners) {
    std::vector<Point2> corners;
    for (const nlohmann::json& jsonCorner : jsonCorners) {
        corners.push_back({jsonCorner.at(0).get<double>(), jsonCorner.at(1).get<double>()});
    }
    return corners;
}

std::vector<Point3> InputParser::toPoints(const nlohmann::json& jsonPoints) {
    std::vector<Point3> points;
    for (const nlohmann::json& jsonPoint : jsonPoints) {
        points.push_back({jsonPoint.at(0).get<double>(), jsonPoint.at(1).get<double>(), jsonPoint.at(2).get<double>()});
    }
    return points;
}

}  // namespace pvcompute
