// The methods of the roof reconstruction classes from roof_reconstruction.hpp, in the same order as there.
// Written so far: finding the neighbours of the points, detecting the roof planes and removing the
// outliers. Dividing the outline, the lines where the planes meet and building the roof come next.
//
// Design doc: 2.5 (roof reconstruction).

#include "compute/roof_reconstruction.hpp"

#include <algorithm>
#include <numeric>
#include <optional>
#include <utility>

namespace pvcompute {

PointNeighbours::PointNeighbours(const std::vector<Point3>& points, double radius) : neighbours_(points.size()) {
    std::vector<std::size_t> byX(points.size());
    std::iota(byX.begin(), byX.end(), 0);
    std::sort(byX.begin(), byX.end(),
              [&points](std::size_t first, std::size_t second) { return points[first].x < points[second].x; });

    for (std::size_t i = 0; i < byX.size(); ++i) {
        const Point3& point = points[byX[i]];
        for (std::size_t j = i + 1; j < byX.size() && points[byX[j]].x - point.x <= radius; ++j) {
            const Point3& other = points[byX[j]];
            const double dx = other.x - point.x;
            const double dy = other.y - point.y;
            const double dz = other.z - point.z;
            if (dx * dx + dy * dy + dz * dz <= radius * radius) {
                neighbours_[byX[i]].push_back(byX[j]);
                neighbours_[byX[j]].push_back(byX[i]);
            }
        }
    }
}

const std::vector<std::size_t>& PointNeighbours::of(std::size_t point) const {
    return neighbours_[point];
}

std::vector<RoofPlane> RoofPlaneDetector::detect(const std::vector<Point3>& roofPoints) const {
    const PointNeighbours neighbours(roofPoints, NEIGHBOUR_RADIUS);
    std::vector<bool> used(roofPoints.size(), false);
    std::vector<RoofPlane> planes;
    for (const StartPlace& start : startPlacesFlattestFirst(roofPoints, neighbours)) {
        if (used[start.point]) {
            continue;
        }
        std::vector<Point3> surfacePoints = growSurface(start, roofPoints, neighbours, used);
        if (surfacePoints.size() >= MIN_SURFACE_POINTS) {
            const Plane plane = Plane::fittedTo(surfacePoints).value_or(start.localPlane);
            planes.push_back({plane, std::move(surfacePoints)});
        }
    }
    return planes;
}

std::vector<RoofPlaneDetector::StartPlace> RoofPlaneDetector::startPlacesFlattestFirst(
    const std::vector<Point3>& points, const PointNeighbours& neighbours) {
    std::vector<StartPlace> startPlaces;
    for (std::size_t i = 0; i < points.size(); ++i) {
        std::vector<Point3> pointsAround{points[i]};
        for (std::size_t neighbour : neighbours.of(i)) {
            pointsAround.push_back(points[neighbour]);
        }
        const std::optional<Plane> localPlane = Plane::fittedTo(pointsAround);
        if (!localPlane) {
            continue;
        }
        double distanceSum = 0.0;
        for (const Point3& point : pointsAround) {
            distanceSum += localPlane->distanceTo(point);
        }
        startPlaces.push_back({i, *localPlane, distanceSum / static_cast<double>(pointsAround.size())});
    }
    std::stable_sort(startPlaces.begin(), startPlaces.end(),
                     [](const StartPlace& first, const StartPlace& second) { return first.roughness < second.roughness; });
    return startPlaces;
}

std::vector<Point3> RoofPlaneDetector::growSurface(const StartPlace& start, const std::vector<Point3>& points,
                                                   const PointNeighbours& neighbours, std::vector<bool>& used) {
    std::vector<std::size_t> surface{start.point};
    std::vector<Point3> surfacePoints{points[start.point]};
    used[start.point] = true;
    Plane plane = start.localPlane;
    std::size_t sizeForNextFit = MIN_SURFACE_POINTS;
    for (std::size_t i = 0; i < surface.size(); ++i) {
        for (std::size_t neighbour : neighbours.of(surface[i])) {
            if (!used[neighbour] && plane.distanceTo(points[neighbour]) <= MAX_DISTANCE_FROM_PLANE) {
                used[neighbour] = true;
                surface.push_back(neighbour);
                surfacePoints.push_back(points[neighbour]);
            }
        }
        if (surfacePoints.size() >= sizeForNextFit) {
            plane = Plane::fittedTo(surfacePoints).value_or(plane);
            sizeForNextFit *= 2;
        }
    }
    return surfacePoints;
}

std::vector<Point3> RoofReconstructor::removeOutliers(const std::vector<Point3>& roofPoints) {
    const PointNeighbours neighbours(roofPoints, OUTLIER_NEIGHBOUR_RADIUS);
    std::vector<Point3> keptPoints;
    for (std::size_t i = 0; i < roofPoints.size(); ++i) {
        if (neighbours.of(i).size() >= OUTLIER_MIN_NEIGHBOURS) {
            keptPoints.push_back(roofPoints[i]);
        }
    }
    return keptPoints;
}

}  // namespace pvcompute
