#include "cubic_splines.hh"
#include "../../types/data_point.hh"
#include "../../basis/cubic_splines_basis.hh"

#include <cmath>
#include <stdexcept>

/* -------------------------------------------------------------------------- */

DataPoint CubicSplines::compute(double x)
{
    if (x < leftBound.x || x > rightBound.x) {
        throw std::out_of_range("Query is outside the selected spline domain.");
    }
    if (x == rightBound.x) {
        return DataPoint{x, rightBound.y};
    }

    Interval interval = dataSet.get_sample_interval(x);
    const auto& local = coefficients.at(interval.leftBound.x);
    std::vector<double> values = basis.evaluate_basis(x);

    if (values.size() != local.size()) {
        throw std::runtime_error("Basis and coefficient counts do not match.");
    }

    double y = 0.0;
    for (std::size_t j = 0; j < 4; ++j) {
        y += local[j] * values[j];
    }

    return DataPoint{x, y};
}

/* -------------------------------------------------------------------------- */

CubicSplines::CubicSplines(
    DataSet& data, DataPoint left, DataPoint right)
    : Interpolator(data),
      basis(dataSet),
      leftBound(left),
      rightBound(right)
{
}

/* -------------------------------------------------------------------------- */

void CubicSplines::compute_coefficients(DataPoint leftBound, DataPoint rightBound)
{
    std::vector<DataPoint> samples;
    std::vector<double> h;
    std::vector<double> delta;

    const std::size_t count = dataSet.size();
    for (std::size_t i = 0; i < count; ++i) {
        DataPoint point = dataSet.get_point(i);
        if (point.x >= leftBound.x && point.x <= rightBound.x) {
            samples.push_back(point);
        }
    }

    if (samples.size() < 2) {
        throw std::invalid_argument("Cubic splines require at least two samples within the bounds.");

    }

    for (std::size_t i = 0; i + 1 < samples.size(); ++i) {
        double width = samples[i + 1].x - samples[i].x;
        double slope = (samples[i + 1].y - samples[i].y) / width;
        if (!std::isfinite(width) || !std::isfinite(slope)) {
            throw std::invalid_argument("Spline interval width or slope is not finite.");
        }
        h.push_back(width);
        delta.push_back(slope);
    }

    const std::size_t n = samples.size();

    std::vector<double> lower(n, 0.0);
    std::vector<double> diagonal(n, 0.0);
    std::vector<double> upper(n, 0.0);
    std::vector<double> rhs(n, 0.0);

    for (std::size_t i = 1; i < n - 1; ++i) {
        lower[i] = h[i - 1];
        diagonal[i] = 2.0 * (h[i - 1] + h[i]);
        upper[i] = h[i];
        rhs[i] = 6.0 * (delta[i] - delta[i - 1]);
    }

    apply_boundary_conditions(lower, diagonal, upper, rhs);

    for (std::size_t i = 1; i < n; ++i) {
        if (diagonal[i - 1] == 0.0) {
            throw std::runtime_error("Tridiagonal solver encountered a zero pivot.");
        }
        double factor = lower[i] / diagonal[i - 1];
        diagonal[i] -= factor * upper[i - 1];
        rhs[i] -= factor * rhs[i - 1];
    }

    if (diagonal[n - 1] == 0.0) {
        throw std::runtime_error("Tridiagonal solver encountered a zero pivot.");
    }

    std::vector<double> M(n, 0.0);
    M[n - 1] = rhs[n - 1] / diagonal[n - 1];

    for (std::size_t i = n - 1; i > 0; --i) {
        M[i - 1] = (rhs[i - 1] - upper[i - 1] * M[i]) / diagonal[i - 1];
    }

    coefficients.clear();

    for (std::size_t i = 0; i + 1 < n; ++i) {
        coefficients[samples[i].x] = {
            samples[i].y,
            delta[i] - h[i] * (2.0 * M[i] + M[i + 1]) / 6.0,
            M[i] / 2.0,
            (M[i + 1] - M[i]) / (6.0 * h[i])
        };
    }

    this->leftBound = samples.front();
    this->rightBound = samples.back();

}

/* -------------------------------------------------------------------------- */
