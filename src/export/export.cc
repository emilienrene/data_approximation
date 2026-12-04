#include "export.hh"

#include <cmath>
#include <stdexcept>
#include <utility>
#include <vector>

/* -------------------------------------------------------------------------- */

Export::Export(Interpolator& interpolator, Interval bounds, double step)
    : interpolatedData(generate_dataset(interpolator, bounds, step))
{
}

/* -------------------------------------------------------------------------- */

RAMDataSet Export::generate_dataset(Interpolator& interpolator, Interval bounds, double step)
{
    double left = bounds.leftBound.x;
    double right = bounds.rightBound.x;

    if (!std::isfinite(left) || !std::isfinite(right) || left > right) {
        throw std::invalid_argument("Sampling bounds must be finite and ordered.");
    }
    if (!std::isfinite(step) || step <= 0.0) {
        throw std::invalid_argument("Sampling step must be finite and positive.");
    }

    std::vector<DataPoint> points;
    double x = left;

    while (x < right) {
        points.push_back(interpolator.compute(x));
        double next = x + step;
        if (next >= right) {
            break;
        }
        x = next;
    }

    points.push_back(interpolator.compute(right));
    Interval sampledBounds{points.front(), points.back()};
    return RAMDataSet(std::move(points), sampledBounds);
}

/* -------------------------------------------------------------------------- */
