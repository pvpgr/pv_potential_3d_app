// Everything the C++ part reads from input.json: the PVGIS table of the area and the list of buildings.
//
// Design doc: 2.3 (input.json); 2.5 (one file with the table and all buildings).

#pragma once

#include <vector>

#include "data_structure/building.hpp"
#include "data_structure/pvgis_table.hpp"

namespace pvcompute {

// The content of input.json.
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

}  // namespace pvcompute
