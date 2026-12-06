// All data classes of the C++ part in one file. The first group holds what is read from input.json (points,
// buildings, the PVGIS table). The second holds the shapes the roof is rebuilt from and is written as (lines,
// planes, the roof).
//
// The classes only hold data and answer simple questions about it. The larger calculations are classes in
// src/compute/ that use them. Coordinates are metres in EPSG:2180 (x grows to the east, y to the north) and
// heights are metres above sea level.
//
// Design doc: 2.3 (input.json and output.json); 2.4 (lookup table); 2.5 (what Python gathers for each
// building; the roof planes, the lines where they meet, the corners and faces); 2.6 (example).

#pragma once

#include <optional>
#include <string>
#include <vector>

namespace pvcompute {

// A place seen from above, e.g. a corner of a building outline. It is a plain struct and not a class,
// because a point is only two numbers with no rule to protect.
struct Point2 {
    double x;
    double y;
};

// A LiDAR point: a place together with its height.
struct Point3 {
    double x;
    double y;
    double z;
};

// One building from input.json: its BDOT10k ID, its outline and the LiDAR points that belong to it.
// It holds exactly what Python wrote for the building. The calculations only read it, so all data is given
// once to the constructor and can only be read afterwards. The outline is the list of its corners seen from
// above, without repeating the first corner at the end. The ground points come from a ring around the
// building and the roof points from inside the outline. Either list can be empty.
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

// The PVGIS table from input.json: yearly sunlight and yearly energy from 1 kWp of panels for each pair of
// roof slope and roof direction. Row i of both value tables belongs to slopes()[i] and column j to
// azimuths()[j]. Slope is in degrees from flat. Azimuth is a compass direction in degrees (0 north, 90 east,
// 180 south, 270 west). Python downloads the table once for the centre of the area, so all buildings share
// it. Reading the values for the slope and direction of a roof face, also between the table positions, will
// be methods of this class.
class PvgisTable {
public:
    // Creates the table from its slopes, its azimuths and the two value tables (one row per slope, one column per azimuth).
    PvgisTable(std::vector<double> slopes, std::vector<double> azimuths, std::vector<std::vector<double>> irradiation,
               std::vector<std::vector<double>> yieldPerKwp);

    // Returns the roof slopes of the table rows, in degrees.
    const std::vector<double>& slopes() const;
    // Returns the roof directions of the table columns, as compass azimuths in degrees.
    const std::vector<double>& azimuths() const;
    // Returns the yearly sunlight on the roof surface in kWh/m² (pvgis.irradiation).
    const std::vector<std::vector<double>>& irradiation() const;
    // Returns the yearly energy produced by 1 kWp of panels in kWh (pvgis.yield).
    const std::vector<std::vector<double>>& yieldPerKwp() const;

private:
    std::vector<double> slopes_;
    std::vector<double> azimuths_;
    std::vector<std::vector<double>> irradiation_;
    std::vector<std::vector<double>> yieldPerKwp_;
};

// Everything the C++ part reads from input.json: the PVGIS table of the area and the list of buildings.
class InputData {
public:
    // Creates the input from the PVGIS table and the buildings.
    InputData(PvgisTable pvgisTable, std::vector<Building> buildings);

    // Returns the PVGIS table shared by all buildings.
    const PvgisTable& pvgisTable() const;
    // Returns the buildings in the order they have in input.json.
    const std::vector<Building>& buildings() const;

private:
    PvgisTable pvgisTable_;
    std::vector<Building> buildings_;
};

// A straight line on the map seen from above, such as the ridge where two sides of a roof meet. It is kept
// as the equation a*x + b*y + c = 0. It is the place where two neighbouring roof planes have the same
// height, and the building outline is cut along it into the parts of the roof. Cutting needs to know on
// which side of the line a corner lies and where along the line the outline crosses it.
class Line {
public:
    // Creates the line a*x + b*y + c = 0.
    Line(double a, double b, double c);

    // Returns how far the place lies from the line in metres: positive on one side, negative on the other.
    double signedDistance(const Point2& place) const;
    // Returns the position of the place along the line in metres, used to sort the places where an outline crosses it.
    double positionAlong(const Point2& place) const;

private:
    double a_;
    double b_;
    double c_;
};

// A flat surface in space given as its height z = a*x + b*y + c above every place (x, y) of the map. Every
// roof face lies on one plane. The plane is fitted to the LiDAR points of the face, tells how far another
// point lies from it, gives together with a neighbouring plane the line where the two faces meet, and gives
// the height of the face corners. Roof faces are never vertical, so a plane can always be written as a
// height above the map.
class Plane {
public:
    // Creates the plane z = a*x + b*y + c.
    Plane(double a, double b, double c);

    // Returns the plane whose heights fit the heights of the points best (least squares), or nothing when there are fewer than 3 points or they lie on one line.
    static std::optional<Plane> fittedTo(const std::vector<Point3>& points);

    // Returns the height of the plane above the place.
    double heightAt(const Point2& place) const;
    // Returns the distance in metres from the point to the plane.
    double distanceTo(const Point3& point) const;
    // Returns the line on the map where this plane and the other one have the same height, or nothing when they are parallel.
    std::optional<Line> intersectionWith(const Plane& other) const;

private:
    static constexpr double ON_ONE_LINE_TOLERANCE = 1e-9;

    double a_;
    double b_;
    double c_;
};

// The rebuilt roof of one building: its corners (vertices) and its faces, as written to output.json. Every
// face is the list of its corner numbers in the order of walking around its edge, and the numbers start
// at 0. Faces that touch share corners: a corner at the same place as an existing one gets that corner's
// number, as in the design doc example, where both faces of a gable roof use the two ends of the ridge.
// A new Roof has no corners and no faces, which is the empty roof of a building without roof points.
class Roof {
public:
    // Returns the corners of the roof.
    const std::vector<Point3>& vertices() const;
    // Returns the faces of the roof, each as the list of its corner numbers.
    const std::vector<std::vector<int>>& faces() const;

    // Adds a face with the given corners, reusing the number of every corner the roof already has at the same place.
    void addFace(const std::vector<Point3>& corners);

private:
    std::vector<Point3> vertices_;
    std::vector<std::vector<int>> faces_;
};

}  // namespace pvcompute
