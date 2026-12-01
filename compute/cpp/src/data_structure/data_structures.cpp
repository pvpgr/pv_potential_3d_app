// The methods of the data classes from data_structures.hpp, in the same order as there. Building,
// PvgisTable and InputData keep the data given to their constructors and hand it out. The methods of
// Line, Plane and Roof are not written yet; they come together with the roof calculations.
//
// Design doc: 2.3 (input.json and output.json); 2.5 (the roof).

#include "data_structure/data_structures.hpp"

#include <utility>

namespace pvcompute {

Building::Building(std::string id, std::vector<Point2> footprint, std::vector<Point3> groundPoints,
                   std::vector<Point3> roofPoints)
    : id_(std::move(id)),
      footprint_(std::move(footprint)),
      groundPoints_(std::move(groundPoints)),
      roofPoints_(std::move(roofPoints)) {}

const std::string& Building::id() const {
    return id_;
}

const std::vector<Point2>& Building::footprint() const {
    return footprint_;
}

const std::vector<Point3>& Building::groundPoints() const {
    return groundPoints_;
}

const std::vector<Point3>& Building::roofPoints() const {
    return roofPoints_;
}

const double Building::calculateBaseGroundHeight(std::vector<Point3> groundPoints) const {
    if (groundPoints.empty()) {
        // Later decide what to return if vector is empty. Maybe lowest roof point?
        return 0.0;
    }
    double sum = 0.0;
    for (const Point3& ground_point : groundPoints) {
        sum += ground_point.z;
    }
    return sum / groundPoints.size();
}

PvgisTable::PvgisTable(std::vector<double> slopes, std::vector<double> azimuths,
                       std::vector<std::vector<double>> irradiation, std::vector<std::vector<double>> yieldPerKwp)
    : slopes_(std::move(slopes)),
      azimuths_(std::move(azimuths)),
      irradiation_(std::move(irradiation)),
      yieldPerKwp_(std::move(yieldPerKwp)) {}

const std::vector<double>& PvgisTable::slopes() const {
    return slopes_;
}

const std::vector<double>& PvgisTable::azimuths() const {
    return azimuths_;
}

const std::vector<std::vector<double>>& PvgisTable::irradiation() const {
    return irradiation_;
}

const std::vector<std::vector<double>>& PvgisTable::yieldPerKwp() const {
    return yieldPerKwp_;
}

InputData::InputData(PvgisTable pvgisTable, std::vector<Building> buildings)
    : pvgisTable_(std::move(pvgisTable)), buildings_(std::move(buildings)) {}

const PvgisTable& InputData::pvgisTable() const {
    return pvgisTable_;
}

const std::vector<Building>& InputData::buildings() const {
    return buildings_;
}

}  // namespace pvcompute
