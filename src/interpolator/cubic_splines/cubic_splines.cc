/// @file src/interpolator/cubic_splines/cubic_splines.cc
/* -------------------------------------------------------------------------- */
#include "interpolator/cubic_splines/cubic_splines.hh"
#include <cmath>
#include <ostream>
#include <stdexcept>
#include <utility>

/// Endpoint equation type used by the spline solver.
using BoundaryEquation = CubicSplines::BoundaryEquation;
/// Identifies the endpoint at which a boundary rule is applied.
using End = CubicSplines::End;

/* -------------------------------------------------------------------------- */

static double checked_width(DataPoint left, DataPoint right) {
    const double width = right.x() - left.x();
    if (!(width > 0) || !std::isfinite(width))
        throw std::invalid_argument("Invalid spline interval width");
    return width;
}

/* -------------------------------------------------------------------------- */

static double checked_slope(DataPoint left, DataPoint right, double width) {
    const double slope = (right.y() - left.y()) / width;
    if (!std::isfinite(slope)) throw std::invalid_argument("Invalid spline interval slope");
    return slope;
}

/* -------------------------------------------------------------------------- */

static BoundaryEquation boundary_equation(const DataSet& data, std::size_t intervals,
                                          End end, const CubicSplines::BoundaryRule& rule) {
    const bool leftEnd = end == End::left;
    const auto first = leftEnd ? 0 : intervals - 1;
    const auto left = data.get_point(first);
    const auto right = data.get_point(first + 1);
    const double width = checked_width(left, right);
    double nextWidth = 0;
    if (intervals > 1)
        nextWidth = leftEnd ? checked_width(right, data.get_point(2))
                            : checked_width(data.get_point(first - 1), left);
    const auto equation = rule({end, intervals, width, checked_slope(left, right, width), nextWidth});
    if (!std::isfinite(equation.endpoint) || equation.endpoint == 0 ||
        !std::isfinite(equation.neighbor) || !std::isfinite(equation.next) ||
        !std::isfinite(equation.rhs) || (intervals == 1 && equation.next != 0))
        throw std::invalid_argument("Invalid spline endpoint equation");
    return equation;
}

/* -------------------------------------------------------------------------- */

static double checked_pivot(double pivot) {
    if (pivot == 0 || !std::isfinite(pivot))
        throw std::runtime_error("Invalid pivot in spline solve");
    return pivot;
}

/* -------------------------------------------------------------------------- */

CubicSplines::CubicSplines(DataSet& data, BoundaryConditions boundaries)
    : dataSet(data), boundaries(std::move(boundaries)) {
    if (!this->boundaries.left || !this->boundaries.right)
        throw std::invalid_argument("Both spline endpoint rules are required");
    compute_coefficients();
}

/* -------------------------------------------------------------------------- */

CubicSplines::BoundaryRule CubicSplines::prescribed_slope(double value) {
    return [value](const BoundaryContext& geometry) -> BoundaryEquation {
        const double difference = geometry.end == End::left ? geometry.slope - value : value - geometry.slope;
        return {2, 1, 0, 6 * difference / geometry.width};
    };
}

/* -------------------------------------------------------------------------- */

CubicSplines::BoundaryRule CubicSplines::prescribed_curvature(double value) {
    return [value](const BoundaryContext&) -> BoundaryEquation { return {1, 0, 0, value}; };
}

/* -------------------------------------------------------------------------- */

CubicSplines::BoundaryRule CubicSplines::not_a_knot() {
    return [](const BoundaryContext& geometry) -> BoundaryEquation {
        if (geometry.intervals < 2)
            throw std::invalid_argument("A single not-a-knot boundary needs at least three knots");
        const double ratio = geometry.width / geometry.nextWidth;
        return {1, -(1 + ratio), ratio, 0};
    };
}

/* -------------------------------------------------------------------------- */

CubicSplines::BoundaryConditions CubicSplines::BoundaryConditions::natural() {
    return {prescribed_curvature(0), prescribed_curvature(0)};
}

/* -------------------------------------------------------------------------- */

CubicSplines::BoundaryConditions CubicSplines::BoundaryConditions::clamped(double leftSlope, double rightSlope) {
    return {prescribed_slope(leftSlope), prescribed_slope(rightSlope)};
}

/* -------------------------------------------------------------------------- */

CubicSplines::BoundaryConditions CubicSplines::BoundaryConditions::not_a_knot() {
    auto rule = [local = CubicSplines::not_a_knot()](const BoundaryContext& geometry) -> BoundaryEquation {
        if (geometry.intervals == 1) return {1, 0, 0, 0};
        // With three knots the two not-a-knot equations coincide. Use a single parabola.
        if (geometry.intervals == 2) return {1, -1, 0, 0};
        return local(geometry);
    };
    return {rule, rule};
}

/* -------------------------------------------------------------------------- */

void CubicSplines::compute_coefficients() {
    const std::size_t n = dataSet.size();
    if (n < 2) throw std::invalid_argument("Cubic splines require at least two selected knots");
    std::vector<DataPoint> samples;
    samples.reserve(n);
    for (std::size_t i = 0; i < n; ++i) samples.push_back(dataSet.get_point(i));
    std::vector<double> h(n - 1), delta(n - 1);
    for (std::size_t i = 0; i + 1 < n; ++i) {
        h[i] = checked_width(samples[i], samples[i + 1]);
        delta[i] = checked_slope(samples[i], samples[i + 1], h[i]);
    }

    std::vector<double> lower(n, 0), diagonal(n, 0), upper(n, 0), rhs(n, 0);
    std::vector<double> lowerSecond(n, 0), upperSecond(n, 0);
    for (std::size_t i = 1; i + 1 < n; ++i) {
        lower[i] = h[i - 1];
        diagonal[i] = 2 * (h[i - 1] + h[i]);
        upper[i] = h[i];
        rhs[i] = 6 * (delta[i] - delta[i - 1]);
    }
    const auto left = boundary_equation(dataSet, n - 1, End::left, boundaries.left);
    const auto right = boundary_equation(dataSet, n - 1, End::right, boundaries.right);
    diagonal[0] = left.endpoint;
    upper[0] = left.neighbor;
    upperSecond[0] = left.next;
    rhs[0] = left.rhs;
    diagonal[n - 1] = right.endpoint;
    lower[n - 1] = right.neighbor;
    lowerSecond[n - 1] = right.next;
    rhs[n - 1] = right.rhs;

    // Thomas elimination, extended by one band for endpoint rules such as not-a-knot.
    for (std::size_t i = 0; i < n; ++i) {
        const double pivot = checked_pivot(diagonal[i]);
        if (i + 1 < n) {
            const double factor = lower[i + 1] / pivot;
            diagonal[i + 1] -= factor * upper[i];
            upper[i + 1] -= factor * upperSecond[i];
            rhs[i + 1] -= factor * rhs[i];
        }
        if (i + 2 < n) {
            const double factor = lowerSecond[i + 2] / pivot;
            lower[i + 2] -= factor * upper[i];
            diagonal[i + 2] -= factor * upperSecond[i];
            rhs[i + 2] -= factor * rhs[i];
        }
    }
    std::vector<double> M(n, 0);
    for (std::size_t i = n; i-- > 0; ) {
        double value = rhs[i];
        if (i + 1 < n) value -= upper[i] * M[i + 1];
        if (i + 2 < n) value -= upperSecond[i] * M[i + 2];
        M[i] = value / checked_pivot(diagonal[i]);
    }
    std::vector<SplinePolynomial> result(n - 1);
    for (std::size_t i = 0; i + 1 < n; ++i) {
        result[i] = {samples[i].y(),
                     delta[i] - h[i] * (2 * M[i] + M[i + 1]) / 6,
                     M[i] / 2,
                     (M[i + 1] - M[i]) / (6 * h[i])};
        for (double coefficient : result[i])
            if (!std::isfinite(coefficient))
                throw std::runtime_error("Non-finite cubic spline coefficient");
    }
    polynomials = std::move(result);
}

/* -------------------------------------------------------------------------- */

DataPoint CubicSplines::compute(double x) {
    const auto lastKnot = dataSet.size() - 1;
    const auto left = dataSet.interval_index(x);
    const auto knot = dataSet.get_point(left);
    if (x == knot.x()) return knot;
    if (left + 1 == lastKnot) {
        auto last = dataSet.get_point(lastKnot);
        if (x == last.x()) return last;
    }
    const auto p = polynomials.at(left);
    const double t = x - knot.x();
    return {x, ((p[3]*t + p[2])*t + p[1])*t + p[0]};
}

/* -------------------------------------------------------------------------- */

void CubicSplines::write_coefficients(std::ostream& output) const {
    output << "x_left,x_right,a,b,c,d\n";
    for (std::size_t i = 0; i < polynomials.size(); ++i) {
        output << dataSet.get_point(i).x() << ',' << dataSet.get_point(i + 1).x();
        for (double coefficient : polynomials[i]) output << ',' << coefficient;
        output << '\n';
    }
}

/* -------------------------------------------------------------------------- */

CubicSplines::~CubicSplines() = default;

/* -------------------------------------------------------------------------- */
