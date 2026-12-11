#include "types/interval.hh"
#include <stdexcept>

Interval::Interval(ScalarDataPoint left, ScalarDataPoint right) : leftEndpoint(left), rightEndpoint(right) {
    if (left.x() > right.x())
        throw std::invalid_argument("Range endpoints must be ordered.");
}

ScalarDataPoint Interval::leftBound() const noexcept { return leftEndpoint; }
ScalarDataPoint Interval::rightBound() const noexcept { return rightEndpoint; }
