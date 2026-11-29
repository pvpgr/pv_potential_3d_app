// Points of a building: a corner of its outline seen from above (x, y) and a LiDAR point (x, y, z).
//
// Coordinates are metres in EPSG:2180 (x grows to the east, y to the north); z is the height in metres
// above sea level. They are plain structs, not classes, because a point is only two or three numbers
// with no rule to protect.
//
// Design doc: 2.3 (footprint, ground_points and roof_points of input.json).

#pragma once

namespace pvcompute {

// A place seen from above, e.g. a corner of a building outline.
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

}  // namespace pvcompute
