// The InputData class: keeps the PVGIS table and the buildings given to its constructor and hands them out.
//
// Design doc: 2.3 (input.json).

#include "data_structure/input_data.hpp"

#include <utility>

namespace pvcompute {

InputData::InputData(PvgisTable pvgisTable, std::vector<Building> buildings)
    : pvgisTable_(std::move(pvgisTable)), buildings_(std::move(buildings)) {}

const PvgisTable& InputData::pvgisTable() const {
    return pvgisTable_;
}

const std::vector<Building>& InputData::buildings() const {
    return buildings_;
}

}  // namespace pvcompute
