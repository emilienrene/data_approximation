/// @file src/types/interval.cc
/* -------------------------------------------------------------------------- */
#include "types/interval.hh"
#include <stdexcept>

/* -------------------------------------------------------------------------- */

Interval::Interval(DataPoint left, DataPoint right) : leftEndpoint(left), rightEndpoint(right) {
    if (left.x() > right.x())
        throw std::invalid_argument("Range endpoints must be ordered.");
}

/* -------------------------------------------------------------------------- */

DataPoint Interval::leftBound() const noexcept { return leftEndpoint; }

/* -------------------------------------------------------------------------- */

DataPoint Interval::rightBound() const noexcept { return rightEndpoint; }

/* -------------------------------------------------------------------------- */
