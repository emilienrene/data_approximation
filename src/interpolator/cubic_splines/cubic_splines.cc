#include <ostream>
#include "cubic_splines.hh"
#include "../../point_parser/binary_parser.hh"
#include <algorithm>
#include <cmath>
#include <fstream>
#include <stdexcept>

/// Reduced equation saved for backward substitution on one interval.
struct SplineRow {
    double constant; ///< Constant in left curvature = constant - factor * right curvature.
    double factor;   ///< Multiplier of the right curvature.
    double y;        ///< Ordinate of the left knot.
    double width;    ///< Distance between the two knots.
    double slope;    ///< Secant slope between the two knots.
};

static SplineRow forward_step(DataPoint left, DataPoint right, const SplineRow* previous,
                              bool prescribedSlope, double endValue) {
    const double width = right.x() - left.x();
    const double slope = (right.y() - left.y()) / width;
    if (!(width > 0) || !std::isfinite(width) || !std::isfinite(slope))
        throw std::invalid_argument("Invalid spline interval");

    if (!previous) {
        if (prescribedSlope)
            return {3 * (slope - endValue) / width, 0.5, left.y(), width, slope};
        return {endValue, 0, left.y(), width, slope};
    }

    // Equal slopes on either side of this knot give the interior equation.
    const double diagonal = 2 * (previous->width + width) - previous->width * previous->factor;
    const double rhs = 6 * (slope - previous->slope) - previous->width * previous->constant;
    if (!(diagonal > 0) || !std::isfinite(diagonal))
        throw std::runtime_error("Invalid pivot in spline solve");
    return {rhs / diagonal, width / diagonal, left.y(), width, slope};
}

static double final_curvature(const SplineRow& last, bool prescribedSlope, double endValue) {
    if (!prescribedSlope) return endValue;
    // At the right end: M_left + 2*M_right = 6*(end slope - interval slope)/width.
    return (6 * (endValue - last.slope) / last.width - last.constant) / (2 - last.factor);
}

// With the right curvature known, the saved equation determines the left one.
// Carry that curvature to the next interval as we move backwards.
static SplinePolynomial backward_step(const SplineRow& row, double& rightCurvature) {
    const double leftCurvature = row.constant - row.factor * rightCurvature;
    SplinePolynomial polynomial{
        row.y,
        row.slope - row.width * (2 * leftCurvature + rightCurvature) / 6,
        leftCurvature / 2,
        (rightCurvature - leftCurvature) / (6 * row.width)
    };
    for (double value : polynomial)
        if (!std::isfinite(value)) throw std::runtime_error("Non-finite cubic spline coefficient");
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
                        std::size_t chunkSize, bool prescribedSlope, double endValue,
                        const std::filesystem::path& directory) {
    auto forward = open_output(directory / "rows");
    SplineRow previous{};
    for (std::size_t start = 0; start < intervals; ) {
        const auto count = std::min(chunkSize, intervals - start);
        auto knots = data.read_intervals(start, count);
        std::vector<SplineRow> rows(count);
        for (std::size_t j = 0; j < count; ++j) {
            previous = forward_step(knots[j], knots[j + 1], start + j == 0 ? nullptr : &previous,
                                    prescribedSlope, endValue);
            rows[j] = previous;
        }
        forward.write(reinterpret_cast<const char*>(rows.data()), count * sizeof(SplineRow));
        start += count;
    }
    forward.close();

    double curvature = final_curvature(previous, prescribedSlope, endValue);
    BinaryParser saved(directory / "rows", sizeof(SplineRow));
    auto output = open_output(directory / "coefficients");
    for (std::size_t end = intervals; end > 0; ) {
        const auto count = std::min(chunkSize, end);
        const auto start = end - count;
        std::vector<SplineRow> rows(count);
        saved.read_records(start, count, rows.data());
        std::vector<SplinePolynomial> block(count);
        for (std::size_t j = count; j-- > 0; )
            block[j] = backward_step(rows[j], curvature);
        output.seekp(start * sizeof(SplinePolynomial));
        output.write(reinterpret_cast<const char*>(block.data()), count * sizeof(SplinePolynomial));
        end = start;
    }
    output.close();
}

CubicSplines::CubicSplines(DataSet& data,
                           std::size_t chunkIntervals)
    : CubicSplines(data, {Derivative::first, 0.0}, chunkIntervals) {}

CubicSplines::CubicSplines(DataSet& data,
                           EndpointCondition condition, std::size_t chunkIntervals)
    : dataSet(data), condition(condition), chunkIntervals(chunkIntervals) {
    if (!chunkIntervals) throw std::invalid_argument("Spline chunk size must be positive");
    compute_coefficients();
}

void CubicSplines::compute_coefficients() {
    const auto knots = dataSet.size();
    if (knots < 2) throw std::invalid_argument("Cubic splines require at least two selected knots");
    const std::size_t intervals = knots - 1;
    const bool prescribedSlope = condition.order == Derivative::first;

    if (auto stream = dynamic_cast<const Streamable<DataPoint>*>(&dataSet)) {
        auto work = scratch_files::create_directory(std::filesystem::temp_directory_path());
        fit_on_disk(*stream, intervals, chunkIntervals, prescribedSlope, condition.value, *work);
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
                                        prescribedSlope, condition.value));
            a = b;
        }
        double curvature = final_curvature(rows.back(), prescribedSlope, condition.value);
        std::vector<SplinePolynomial> result(intervals);
        for (std::size_t i = intervals; i-- > 0; )
            result[i] = backward_step(rows[i], curvature);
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
