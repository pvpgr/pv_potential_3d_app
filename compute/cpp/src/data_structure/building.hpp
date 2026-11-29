// One building from input.json: its BDOT10k ID, its outline and the LiDAR points that belong to it.
//
// It holds exactly what Python wrote for the building. The calculation steps only read it, so all data is
// given once to the constructor and can only be read afterwards. The outline is the list of its corners
// seen from above, without repeating the first corner at the end. The ground points come from a ring
// around the building, the roof points from inside the outline; either list can be empty.
//
// Design doc: 2.3 (buildings in input.json); 2.5 (what Python gathers for each building).

#pragma once

#include <string>
#include <vector>

#include "data_structure/point.hpp"

namespace pvcompute {

// One building as read from input.json.
class Building {
public:
    // Creates the building from its ID, the corners of its outline, its ground points and its roof points.
    Building(std::string id, std::vector<Point2> footprint, std::vector<Point3> groundPoints,
             std::vector<Point3> roofPoints);

    // Returns the BDOT10k ID of the building, which output.json repeats unchanged.
    const std::string& id() const;
    // Returns the corners of the building outline.
    const std::vector<Point2>& footprint() const;
    // Returns the LiDAR ground points around the building, from which the ground height is found.
    const std::vector<Point3>& groundPoints() const;
    // Returns the LiDAR points of the roof inside the outline, from which the roof is rebuilt.
    const std::vector<Point3>& roofPoints() const;
    // Calculates and returns base ground height of the building based on the avarage of the ground points
    const double calculateBaseGroundHeight(std::vector<Point3> groundPoints) const;

private:
    std::string id_;
    std::vector<Point2> footprint_;
    std::vector<Point3> groundPoints_;
    std::vector<Point3> roofPoints_;
};

}  // namespace pvcompute
