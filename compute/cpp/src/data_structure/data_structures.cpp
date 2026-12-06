// The methods of the data classes from data_structures.hpp, in the same order as there. Building,
// PvgisTable and InputData keep the data given to their constructors and hand it out. Plane can already
// be fitted to points, give its height and its distance to a point. Fitting first subtracts the average
// point, so the large EPSG:2180 coordinates do not spoil the precision. The line where two planes meet and
// the methods of Line and Roof are not written yet; they come with the next parts of the roof work.
//
// Design doc: 2.3 (input.json and output.json); 2.5 (the roof).

#include "data_structure/data_structures.hpp"

#include <cmath>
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

Plane::Plane(double a, double b, double c) : a_(a), b_(b), c_(c) {}

std::optional<Plane> Plane::fittedTo(const std::vector<Point3>& points) {
    if (points.size() < 3) {
        return std::nullopt;
    }
    const double count = static_cast<double>(points.size());
    double meanX = 0.0;
    double meanY = 0.0;
    double meanZ = 0.0;
    for (const Point3& point : points) {
        meanX += point.x;
        meanY += point.y;
        meanZ += point.z;
    }
    meanX /= count;
    meanY /= count;
    meanZ /= count;

    double xx = 0.0;
    double xy = 0.0;
    double yy = 0.0;
    double xz = 0.0;
    double yz = 0.0;
    for (const Point3& point : points) {
        const double dx = point.x - meanX;
        const double dy = point.y - meanY;
        const double dz = point.z - meanZ;
        xx += dx * dx;
        xy += dx * dy;
        yy += dy * dy;
        xz += dx * dz;
        yz += dy * dz;
    }
    const double determinant = xx * yy - xy * xy;
    if (determinant <= ON_ONE_LINE_TOLERANCE * xx * yy) {
        return std::nullopt;
    }
    const double a = (xz * yy - yz * xy) / determinant;
    const double b = (yz * xx - xz * xy) / determinant;
    return Plane(a, b, meanZ - a * meanX - b * meanY);
}

double Plane::heightAt(const Point2& place) const {
    return a_ * place.x + b_ * place.y + c_;
}

double Plane::distanceTo(const Point3& point) const {
    return std::abs(point.z - heightAt({point.x, point.y})) / std::sqrt(1.0 + a_ * a_ + b_ * b_);
}

}  // namespace pvcompute
