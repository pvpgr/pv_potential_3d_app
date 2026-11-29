// The PvgisTable class: keeps the PVGIS table given to its constructor and hands it out.
//
// Design doc: 2.3 (pvgis in input.json).

#include "data_structure/pvgis_table.hpp"

#include <utility>

namespace pvcompute {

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

}  // namespace pvcompute
