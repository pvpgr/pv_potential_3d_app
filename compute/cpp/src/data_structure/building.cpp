// The Building class: keeps the data given to its constructor and hands it out to the calculation steps.
//
// Design doc: 2.3 (buildings in input.json).

#include "data_structure/building.hpp"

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

}  // namespace pvcompute
