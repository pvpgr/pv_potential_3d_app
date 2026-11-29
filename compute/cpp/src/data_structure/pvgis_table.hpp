// The PVGIS table from input.json: yearly sunlight and yearly energy from 1 kWp of panels for each pair of
// roof slope and roof direction.
//
// Row i of both value tables belongs to slopes()[i] and column j to azimuths()[j]. Slope is in degrees from
// flat; azimuth is a compass direction in degrees (0 north, 90 east, 180 south, 270 west). Python downloads
// the table once for the centre of the area, so all buildings share it. Reading values between the table
// positions for a roof face (step 8) will be a calculation class that uses this one.
//
// Design doc: 2.3 (pvgis in input.json); 2.4 (lookup table); 2.5 step 8.

#pragma once

#include <vector>

namespace pvcompute {

// The PVGIS table of the area as read from input.json.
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

}  // namespace pvcompute
