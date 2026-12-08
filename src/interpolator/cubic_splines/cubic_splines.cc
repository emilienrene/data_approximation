#include <ostream>
#include "cubic_splines.hh"
#include "../../point_parser/binary_parser.hh"
#include <algorithm>
#include <cmath>
#include <fstream>
#include <stdexcept>
#include <utility>

using BoundaryEquation = CubicSplines::BoundaryEquation;
using End = CubicSplines::End;

/// Reduced equation saved for backward substitution on one interval.
struct SplineRow {
    double constant; ///< Constant in the reduced equation for the left curvature.
    double factor; ///< Multiplier subtracted for the next curvature.
    double secondFactor; ///< Multiplier subtracted for the curvature two knots ahead.
    double y; ///< Ordinate of the left knot.
    double width; ///< Distance between the two knots.
    double slope; ///< Secant slope between the two knots.
};

static double checked_width(DataPoint left, DataPoint right) {
    const double width = right.x() - left.x();
    if (!(width > 0) || !std::isfinite(width))
        throw std::invalid_argument("Invalid spline interval width");
    return width;
}

static double checked_slope(DataPoint left, DataPoint right, double width) {
    const double slope = (right.y() - left.y()) / width;
    if (!std::isfinite(slope)) throw std::invalid_argument("Invalid spline interval slope");
    return slope;
}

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

static double checked_pivot(double pivot) {
    if (pivot == 0 || !std::isfinite(pivot))
        throw std::runtime_error("Invalid pivot in spline solve");
    return pivot;
}

static SplineRow forward_step(DataPoint left, DataPoint right, const SplineRow* previous,
                              const BoundaryEquation& boundary) {
    const double width = checked_width(left, right);
    const double slope = checked_slope(left, right, width);
    if (!previous) {
        return {boundary.rhs / boundary.endpoint, boundary.neighbor / boundary.endpoint,
                boundary.next / boundary.endpoint, left.y(), width, slope};
    }

    // Equal slopes across the interior knot give a tridiagonal equation.
    // Substituting the first boundary row may also change the upper diagonal.
    const double diagonal = checked_pivot(2 * (previous->width + width) - previous->width * previous->factor);
    const double upper = width - previous->width * previous->secondFactor;
    const double rhs = 6 * (slope - previous->slope) - previous->width * previous->constant;
    return {rhs / diagonal, upper / diagonal, 0, left.y(), width, slope};
}

static double final_curvature(const SplineRow& last, const SplineRow& beforeLast,
                              const BoundaryEquation& boundary) {
    // Substitute the last two reduced rows into the right boundary equation.
    const double nextConstant = beforeLast.constant - beforeLast.factor * last.constant;
    const double nextFactor = beforeLast.secondFactor - beforeLast.factor * last.factor;
    const double pivot = checked_pivot(boundary.endpoint - boundary.neighbor * last.factor
                                       - boundary.next * nextFactor);
    return (boundary.rhs - boundary.neighbor * last.constant - boundary.next * nextConstant) / pivot;
}

// With the right curvature known, the saved equation determines the left one.
// Carry that curvature to the next interval as we move backwards.
static SplinePolynomial backward_step(const SplineRow& row, double& rightCurvature, double& nextCurvature) {
    const double leftCurvature = row.constant - row.factor * rightCurvature
                                - row.secondFactor * nextCurvature;
    SplinePolynomial polynomial{
        row.y,
        row.slope - row.width * (2 * leftCurvature + rightCurvature) / 6,
        leftCurvature / 2,
        (rightCurvature - leftCurvature) / (6 * row.width)
    };
    for (double value : polynomial)
        if (!std::isfinite(value)) throw std::runtime_error("Non-finite cubic spline coefficient");
    nextCurvature = rightCurvature;
    rightCurvature = leftCurvature;
    return polynomial;
}

static std::ofstream open_output(const std::filesystem::path& path) {
    std::ofstream output;
    output.exceptions(std::ios::badbit | std::ios::failbit);
    output.open(path, std::ios::binary);
    return output;
}

static void fit_on_disk(const Streamable<DataPoint>& data, std::size_t intervals,
                        std::size_t chunkSize, const BoundaryEquation& left, const BoundaryEquation& right,
                        const std::filesystem::path& directory) {
    auto forward = open_output(directory / "rows");
    SplineRow previous{}, beforeLast{};
    for (std::size_t start = 0; start < intervals; ) {
        const auto count = std::min(chunkSize, intervals - start);
        auto knots = data.read_intervals(start, count);
        std::vector<SplineRow> rows(count);
        for (std::size_t j = 0; j < count; ++j) {
            beforeLast = previous;
            previous = forward_step(knots[j], knots[j + 1], start + j == 0 ? nullptr : &previous,
                                    left);
            rows[j] = previous;
        }
        forward.write(reinterpret_cast<const char*>(rows.data()), count * sizeof(SplineRow));
        start += count;
    }
    forward.close();

    double curvature = final_curvature(previous, beforeLast, right);
    double nextCurvature = 0;
    BinaryParser saved(directory / "rows", sizeof(SplineRow));
    auto output = open_output(directory / "coefficients");
    for (std::size_t end = intervals; end > 0; ) {
        const auto count = std::min(chunkSize, end);
        const auto start = end - count;
        std::vector<SplineRow> rows(count);
        saved.read_records(start, count, rows.data());
        std::vector<SplinePolynomial> block(count);
        for (std::size_t j = count; j-- > 0; )
            block[j] = backward_step(rows[j], curvature, nextCurvature);
        output.seekp(start * sizeof(SplinePolynomial));
        output.write(reinterpret_cast<const char*>(block.data()), count * sizeof(SplinePolynomial));
        end = start;
    }
    output.close();
}

CubicSplines::CubicSplines(DataSet& data, BoundaryConditions boundaries, std::size_t chunkIntervals)
    : dataSet(data), boundaries(std::move(boundaries)), chunkIntervals(chunkIntervals) {
    if (!this->boundaries.left || !this->boundaries.right)
        throw std::invalid_argument("Both spline endpoint rules are required");
    if (!chunkIntervals) throw std::invalid_argument("Spline chunk size must be positive");
    compute_coefficients();
}

CubicSplines::BoundaryRule CubicSplines::prescribed_slope(double value) {
    return [value](const BoundaryContext& geometry) -> BoundaryEquation {
        const double difference = geometry.end == End::left ? geometry.slope - value : value - geometry.slope;
        return {2, 1, 0, 6 * difference / geometry.width};
    };
}

CubicSplines::BoundaryRule CubicSplines::prescribed_curvature(double value) {
    return [value](const BoundaryContext&) -> BoundaryEquation { return {1, 0, 0, value}; };
}

CubicSplines::BoundaryRule CubicSplines::not_a_knot() {
    return [](const BoundaryContext& geometry) -> BoundaryEquation {
        if (geometry.intervals < 2)
            throw std::invalid_argument("A single not-a-knot boundary needs at least three knots");
        const double ratio = geometry.width / geometry.nextWidth;
        return {1, -(1 + ratio), ratio, 0};
    };
}

CubicSplines::BoundaryConditions CubicSplines::BoundaryConditions::natural() {
    return {prescribed_curvature(0), prescribed_curvature(0)};
}

CubicSplines::BoundaryConditions CubicSplines::BoundaryConditions::clamped(double leftSlope, double rightSlope) {
    return {prescribed_slope(leftSlope), prescribed_slope(rightSlope)};
}

CubicSplines::BoundaryConditions CubicSplines::BoundaryConditions::not_a_knot() {
    auto rule = [local = CubicSplines::not_a_knot()](const BoundaryContext& geometry) -> BoundaryEquation {
        if (geometry.intervals == 1) return {1, 0, 0, 0};
        // With three knots the two not-a-knot equations coincide. Use a single parabola.
        if (geometry.intervals == 2) return {1, -1, 0, 0};
        return local(geometry);
    };
    return {rule, rule};
}

void CubicSplines::compute_coefficients() {
    const auto knots = dataSet.size();
    if (knots < 2) throw std::invalid_argument("Cubic splines require at least two selected knots");
    const std::size_t intervals = knots - 1;
    const auto left = boundary_equation(dataSet, intervals, End::left, boundaries.left);
    const auto right = boundary_equation(dataSet, intervals, End::right, boundaries.right);

    if (auto stream = dynamic_cast<const Streamable<DataPoint>*>(&dataSet)) {
        auto work = scratch_files::create_directory(std::filesystem::temp_directory_path());
        fit_on_disk(*stream, intervals, chunkIntervals, left, right, *work);
        std::filesystem::remove(*work / "rows");
        file = std::make_unique<SplineCoefficients>(*work / "coefficients");
        scratch = std::move(work);
    } else {
        std::vector<SplineRow> rows;
        rows.reserve(intervals);
        auto a = dataSet.get_point(0);
        for (std::size_t i = 1; i < knots; ++i) {
            auto b = dataSet.get_point(i);
            rows.push_back(forward_step(a, b, rows.empty() ? nullptr : &rows.back(),
                                        left));
            a = b;
        }
        const auto beforeLast = intervals > 1 ? rows[intervals - 2] : SplineRow{};
        double curvature = final_curvature(rows.back(), beforeLast, right);
        double nextCurvature = 0;
        std::vector<SplinePolynomial> result(intervals);
        for (std::size_t i = intervals; i-- > 0; )
            result[i] = backward_step(rows[i], curvature, nextCurvature);
        polynomials = std::move(result);
    }
}

DataPoint CubicSplines::compute(double x) {
    const auto lastKnot = dataSet.size() - 1;
    const auto left = dataSet.interval_index(x);
    const auto knot = dataSet.get_point(left);
    if (x == knot.x()) return knot;
    if (left + 1 == lastKnot) {
        auto last = dataSet.get_point(lastKnot);
        if (x == last.x()) return last;
    }
    const auto p = file ? file->at(left) : polynomials.at(left);
    const double t = x - knot.x();
    return {x, ((p[3]*t + p[2])*t + p[1])*t + p[0]};
}

void CubicSplines::write_coefficients(std::ostream& output) const {
    output << "x_left,x_right,a,b,c,d\n";
    double left = dataSet.get_point(0).x();
    auto row = [&](std::size_t i, const SplinePolynomial& p) {
        const double right = dataSet.get_point(i + 1).x();
        output << left << ',' << right;
        for (double coefficient : p) output << ',' << coefficient;
        output << '\n';
        left = right;
    };
    if (file) {
        for (std::size_t first = 0; first < file->size(); ) {
            auto block = file->read_intervals(first, chunkIntervals);
            for (const auto& p : block) row(first++, p);
        }
    } else {
        for (std::size_t i = 0; i < polynomials.size(); ++i) row(i, polynomials[i]);
    }
}

CubicSplines::~CubicSplines() = default;
