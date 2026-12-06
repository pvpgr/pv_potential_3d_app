// Roof reconstruction: rebuilds the roof of one building from its LiDAR roof points and its outline. It gives
// back the roof corners with their heights and the roof faces, as written to output.json.
//
// The work goes in the order of the design doc. It removes the points that do not belong to the roof,
// detects the flat surfaces (planes) of the roof and finds the lines where neighbouring planes meet (the
// roof edges such as the ridge). Then it divides the outline along these lines into parts with their planes
// and at the end lifts the corners of every part to the height of its plane. The classes in this file
// follow that order. PointNeighbours finds the close points that both removing the outliers and detecting
// the planes need. RoofPlaneDetector detects the planes. FootprintDivider divides the outline.
// RoofReconstructor runs the whole work and does the shorter parts itself.
//
// Design doc: 2.5 (roof reconstruction); 2.4 (flat roof when no planes are found).

#pragma once

#include <cstddef>
#include <vector>

#include "data_structure/data_structures.hpp"

namespace pvcompute {

// The neighbours of every point of a list: the other points closer to it in space than the given radius.
// They are found once for the whole list by sorting the points by x and comparing each point only with
// the points after it whose x differs by less than the radius.
class PointNeighbours {
public:
    // Finds the neighbours of every point of the list within the radius in metres.
    PointNeighbours(const std::vector<Point3>& points, double radius);

    // Returns the positions in the list of the neighbours of the point at the given position.
    const std::vector<std::size_t>& of(std::size_t point) const;

private:
    std::vector<std::vector<std::size_t>> neighbours_;
};

// One flat surface of the roof: its plane and the LiDAR points lying on it.
struct RoofPlane {
    Plane plane;
    std::vector<Point3> points;
};

// Detector of the flat surfaces (planes) of a roof: groups the LiDAR points of one roof into flat surfaces,
// one surface for every roof face (for example the two sides of a gable roof). It gets the roof points with
// the outliers already removed. The design doc does not say how to find the surfaces, so they are grown from
// the flattest places of the roof. For every point a small plane is fitted to it and its neighbours, and the
// average distance of these points from the small plane tells how flat the place is. Starting from the
// flattest place not used yet, a surface takes in neighbouring points as long as they lie close to its
// plane. Its plane is fitted again each time the surface doubles. Across a ridge or a valley the roof bends
// away from the plane, so the surface stops there. Surfaces with too few points (chimneys, edges of dormers,
// noise) are dropped, and their points are left out. No random numbers are used, so the same input always
// gives the same planes. When no surface is found the list is empty and the building gets a flat roof.
class RoofPlaneDetector {
public:
    // Groups the roof points into flat surfaces and returns each with its plane and points; empty when there is none.
    std::vector<RoofPlane> detect(const std::vector<Point3>& roofPoints) const;

private:
    // A place where a surface can start growing: the point, the small plane around it and how far its neighbours lie from that plane on average (0 = perfectly flat).
    struct StartPlace {
        std::size_t point;
        Plane localPlane;
        double roughness;
    };

    // Returns the places where a surface can start, the flattest first; points with too few neighbours for a small plane are left out.
    static std::vector<StartPlace> startPlacesFlattestFirst(const std::vector<Point3>& points,
                                                            const PointNeighbours& neighbours);
    // Grows a surface from the start place over the points not used yet, marks its points as used and returns them.
    static std::vector<Point3> growSurface(const StartPlace& start, const std::vector<Point3>& points,
                                           const PointNeighbours& neighbours, std::vector<bool>& used);

    static constexpr double NEIGHBOUR_RADIUS = 0.75;
    static constexpr double MAX_DISTANCE_FROM_PLANE = 0.15;
    static constexpr std::size_t MIN_SURFACE_POINTS = 30;
};

// One part of the building outline together with the plane of the roof above it.
struct RoofPart {
    std::vector<Point2> corners;
    Plane plane;
};

// Divider of the building outline into roof parts: cuts the outline along the roof edge lines and tells
// which roof plane every part belongs to. The outline is cut with one line after another, so in the end
// every part lies between the lines. The outline can have any shape, also L- or U-shaped. Every part then
// gets the roof plane that has the most of its points inside the part, because the part is the piece of
// the roof lying on that plane. Seen from above, the parts together cover the whole outline.
class FootprintDivider {
public:
    // Cuts the outline with all lines and returns the parts, each with the roof plane that has the most points inside it.
    std::vector<RoofPart> divide(const std::vector<Point2>& footprint, const std::vector<Line>& lines,
                                 const std::vector<RoofPlane>& planes) const;

private:
    // Cuts the part along the line and returns the pieces on both sides of it, or the part itself when the line misses it.
    static std::vector<std::vector<Point2>> splitAlong(const std::vector<Point2>& part, const Line& line);
    // Returns the plane of the roof plane that has the most points inside the part.
    static Plane planeWithMostPoints(const std::vector<Point2>& part, const std::vector<RoofPlane>& planes);
    // Tells whether the place lies inside the part.
    static bool contains(const std::vector<Point2>& part, const Point2& place);
};

// Rebuilder of the roof of a building: runs the whole work in the order of the design doc. The two large
// parts are done by the classes above and the shorter ones by the private methods below. A building
// without roof points gets an empty roof. A building in which no plane is detected gets one flat roof over
// the whole outline.
class RoofReconstructor {
public:
    // Returns the roof of the building: empty when it has no roof points, flat when no plane is detected.
    Roof reconstruct(const Building& building) const;

private:
    // Returns the roof points without the outliers, in their order: a point stays only when enough other roof points lie close to it, so lone points (birds, wires, single wrong hits above or below the roof) are dropped.
    static std::vector<Point3> removeOutliers(const std::vector<Point3>& roofPoints);
    // Returns the lines on the map where neighbouring roof planes meet, i.e. the roof edges such as the ridge.
    static std::vector<Line> intersectionLines(const std::vector<RoofPlane>& planes);
    // Returns one flat plane through the roof points, used as the whole roof when no plane was detected.
    static RoofPlane flatRoofPlane(const std::vector<Point3>& roofPoints);
    // Lifts the corners of every part to the height of its plane and returns the roof made of these corners and faces.
    static Roof buildRoof(const std::vector<RoofPart>& parts);

    static constexpr double OUTLIER_NEIGHBOUR_RADIUS = 1.0;
    static constexpr std::size_t OUTLIER_MIN_NEIGHBOURS = 3;

    RoofPlaneDetector planeDetector_;
    FootprintDivider footprintDivider_;
};

}  // namespace pvcompute
