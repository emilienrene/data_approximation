/// @file src/types/data_point.cc
/* -------------------------------------------------------------------------- */
#include "types/data_point.hh"
#include <cmath>
#include <stdexcept>

/* -------------------------------------------------------------------------- */

DataPoint::DataPoint() : DataPoint(0, 0) {}

/* -------------------------------------------------------------------------- */

DataPoint::DataPoint(double x, double y) : xCoordinate(x), yCoordinate(y) {
    if (!std::isfinite(x) || !std::isfinite(y))
        throw std::invalid_argument("Point coordinates must be finite");
}

/* -------------------------------------------------------------------------- */

double DataPoint::x() const noexcept { return xCoordinate; }

/* -------------------------------------------------------------------------- */

double DataPoint::y() const noexcept { return yCoordinate; }

/* -------------------------------------------------------------------------- */
