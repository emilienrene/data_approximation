#include <ostream>
#include "interpolator/cubic_splines/cubic_splines.hh"
#include "types/spline_row.hh"
#include "data_set/disk_data_set.hh"
#include "record_parser/binary_parser.hh"
#include <algorithm>
#include <cmath>
#include <fstream>
#include <stdexcept>
#include <utility>

/// Endpoint equation type used by the spline solver.
using BoundaryEquation = CubicSplines::BoundaryEquation;
/// Identifies the endpoint at which a boundary rule is applied.
using End = CubicSplines::End;

namespace {
enum RowField { constant, factor, secondFactor, ordinate, intervalWidth, secantSlope };
}

static double checked_width(ScalarDataPoint left, ScalarDataPoint right) {
    const double width = right.x() - left.x();
    if (!(width > 0) || !std::isfinite(width))
        throw std::invalid_argument("Invalid spline interval width");
    return width;
}

static double checked_slope(ScalarDataPoint left, ScalarDataPoint right, double width) {
    const double slope = (right.y() - left.y()) / width;
    if (!std::isfinite(slope)) throw std::invalid_argument("Invalid spline interval slope");
    return slope;
}

// Number of intervals needed before a built-in left equation is determined.
namespace {
struct LocalBoundaryRule {
    std::size_t startupIntervals;
    CubicSplines::BoundaryRule rule;
    BoundaryEquation operator()(const CubicSplines::BoundaryContext& geometry) const {
        return rule(geometry);
    }
};
}

static BoundaryEquation checked_boundary(const CubicSplines::BoundaryContext& geometry,
                                         const CubicSplines::BoundaryRule& rule) {
    const auto equation = rule(geometry);
    if (!std::isfinite(equation.endpoint) || equation.endpoint == 0 ||
        !std::isfinite(equation.neighbor) || !std::isfinite(equation.next) ||
        !std::isfinite(equation.rhs) || (geometry.intervals == 1 && equation.next != 0))
        throw std::invalid_argument("Invalid spline endpoint equation");
    return equation;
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
    return checked_boundary({end, intervals, width, checked_slope(left, right, width), nextWidth}, rule);
}

static double checked_pivot(double pivot) {
    if (pivot == 0 || !std::isfinite(pivot))
        throw std::runtime_error("Invalid pivot in spline solve");
    return pivot;
}

static SplineRow first_row(ScalarDataPoint first, ScalarDataPoint second, const BoundaryEquation& boundary) {
    const double width = checked_width(first, second);
    return SplineRow{{boundary.rhs / boundary.endpoint, boundary.neighbor / boundary.endpoint,
            boundary.next / boundary.endpoint, first.y(), width, checked_slope(first, second, width)}};
}

// Adjacent knots describe this interval, even when more knots are still arriving.
static SplineRow forward_step(ScalarDataPoint knot, ScalarDataPoint nextKnot, const SplineRow& previous) {
    const double width = checked_width(knot, nextKnot);
    const double slope = checked_slope(knot, nextKnot, width);
    // Equal slopes across the interior knot give a tridiagonal equation.
    // Substituting the first boundary row may also change the upper diagonal.
    const double diagonal = checked_pivot(2 * (previous.data()[intervalWidth] + width) - previous.data()[intervalWidth] * previous.data()[factor]);
    const double upper = width - previous.data()[intervalWidth] * previous.data()[secondFactor];
    const double rhs = 6 * (slope - previous.data()[secantSlope]) - previous.data()[intervalWidth] * previous.data()[constant];
    return SplineRow{{rhs / diagonal, upper / diagonal, 0, knot.y(), width, slope}};
}

static double final_curvature(const SplineRow& last, const SplineRow& beforeLast,
                              const BoundaryEquation& boundary) {
    // Substitute the last two reduced rows into the right boundary equation.
    const double nextConstant = beforeLast.data()[constant] - beforeLast.data()[factor] * last.data()[constant];
    const double nextFactor = beforeLast.data()[secondFactor] - beforeLast.data()[factor] * last.data()[factor];
    const double pivot = checked_pivot(boundary.endpoint - boundary.neighbor * last.data()[factor]
                                       - boundary.next * nextFactor);
    return (boundary.rhs - boundary.neighbor * last.data()[constant] - boundary.next * nextConstant) / pivot;
}

// With the right curvature known, the saved equation determines the left one.
// Carry that curvature to the next interval as we move backwards.
static SplinePolynomial backward_step(const SplineRow& row, double& rightCurvature, double& nextCurvature) {
    const double leftCurvature = row.data()[constant] - row.data()[factor] * rightCurvature
                                - row.data()[secondFactor] * nextCurvature;
    SplinePolynomial::Fields fields{
        row.data()[ordinate],
        row.data()[secantSlope] - row.data()[intervalWidth] * (2 * leftCurvature + rightCurvature) / 6,
        leftCurvature / 2,
        (rightCurvature - leftCurvature) / (6 * row.data()[intervalWidth])
    };
    nextCurvature = rightCurvature;
    rightCurvature = leftCurvature;
    return SplinePolynomial{fields};
}

static std::ofstream open_output(const std::filesystem::path& path) {
    std::ofstream output;
    output.exceptions(std::ios::badbit | std::ios::failbit);
    output.open(path, std::ios::binary);
    return output;
}

// Read from the current stream position. An empty block is the EOF signal.
static std::vector<ScalarDataPoint> next_knots(Streamable<ScalarDataPoint>& stream, std::size_t limit,
                                         const ScalarDataPoint* previousEnd) {
    auto block = stream.chunk_streamer(limit);
    if (block.empty()) return block;
    if (block.size() < 2 || block.size() - 1 > limit)
        throw std::runtime_error("Invalid knot count in spline input chunk");
    if (previousEnd && (block.front().x() != previousEnd->x() || block.front().y() != previousEnd->y()))
        throw std::runtime_error("Spline chunks must share their boundary knot");
    return block;
}

// An arbitrary left boundary rule can depend on the final interval count.
// For that case, replay the input from a temporary file after EOF.
static std::size_t spool_knots(Streamable<ScalarDataPoint>& data, std::size_t chunkSize,
                               const std::filesystem::path& path) {
    auto output = open_output(path);
    std::size_t intervals = 0;
    ScalarDataPoint last;
    for (;;) {
        auto block = next_knots(data, chunkSize, intervals ? &last : nullptr);
        if (block.empty()) break;
        const std::size_t skip = intervals ? 1 : 0;
        BinaryParser<ScalarDataPoint>::write_records(output, block.data() + skip, block.size() - skip);
        intervals += block.size() - 1;
        last = block.back();
    }
    output.close();
    return intervals;
}

static void solve_backwards(std::size_t intervals, std::size_t chunkSize, const SplineRow& previous,
                            const SplineRow& beforeLast, const CubicSplines::BoundaryRule& rule,
                            const std::filesystem::path& directory) {
    const auto right = checked_boundary({End::right, intervals, previous.data()[intervalWidth], previous.data()[secantSlope], beforeLast.data()[intervalWidth]}, rule);
    double curvature = final_curvature(previous, beforeLast, right);
    double nextCurvature = 0;
    BinaryParser<SplineRow> saved(directory / "rows");
    auto output = open_output(directory / "coefficients");
    for (std::size_t end = intervals; end > 0; ) {
        const auto count = std::min(chunkSize, end);
        const auto start = end - count;
        std::vector<SplineRow> rows(count);
        saved.read_records(start, count, rows.data());
        std::vector<SplinePolynomial> block(count);
        for (std::size_t j = count; j-- > 0; )
            block[j] = backward_step(rows[j], curvature, nextCurvature);
        output.seekp(start * SplinePolynomial::num_elements * sizeof(double));
        BinaryParser<SplinePolynomial>::write_records(output, block.data(), count);
        end = start;
    }
    output.close();
}

static void fit_on_disk(Streamable<ScalarDataPoint>& data, std::size_t chunkSize,
                        const CubicSplines::BoundaryConditions& rules,
                        const std::filesystem::path& directory) {
    const auto local = rules.left.target<LocalBoundaryRule>();
    std::size_t total = 0;
    std::unique_ptr<BinaryParser<ScalarDataPoint>> replay;
    const auto pending = directory / "pending-knots";
    if (!local) {
        total = spool_knots(data, chunkSize, pending);
        replay = std::make_unique<BinaryParser<ScalarDataPoint>>(pending);
    }

    std::size_t consumed = 0;
    ScalarDataPoint last;
    auto read = [&](std::size_t limit) {
        std::vector<ScalarDataPoint> block;
        if (replay) {
            const auto count = std::min(limit, total - consumed);
            if (count) {
                block.resize(count + 1);
                replay->read_records(consumed, count + 1, block.data());
            }
        } else {
            block = next_knots(data, limit, consumed ? &last : nullptr);
        }
        if (!block.empty()) {
            consumed += block.size() - 1;
            last = block.back();
        }
        return block;
    };

    // Natural and clamped rules start with one interval. A not-a-knot
    // rule can require a neighboring width or the three-knot special case.
    const auto startup = local ? local->startupIntervals : std::min<std::size_t>(2, total);
    auto knots = read(std::min(chunkSize, std::max<std::size_t>(1, startup)));
    if (knots.empty()) throw std::invalid_argument("Cubic splines require at least two selected knots");
    bool ended = false;
    while (consumed < startup) {
        auto block = read(std::min(chunkSize, startup - consumed));
        if (block.empty()) {
            ended = true;
            break;
        }
        knots.insert(knots.end(), block.begin() + 1, block.end());
    }
    const auto width = checked_width(knots[0], knots[1]);
    const auto left = checked_boundary({End::left, local ? consumed : total, width,
                                        checked_slope(knots[0], knots[1], width),
                                        knots.size() > 2 ? checked_width(knots[1], knots[2]) : 0}, rules.left);
    auto forward = open_output(directory / "rows");
    SplineRow previous = first_row(knots[0], knots[1], left);
    SplineRow beforeLast{};
    {
        std::vector<SplineRow> rows{previous};
        std::size_t firstInterval = 1;
        while (!knots.empty()) {
            rows.reserve(knots.size() - 1);
            for (std::size_t i = firstInterval; i + 1 < knots.size(); ++i) {
                beforeLast = previous;
                previous = forward_step(knots[i], knots[i + 1], beforeLast);
                rows.push_back(previous);
            }
            BinaryParser<SplineRow>::write_records(forward, rows.data(), rows.size());
            knots = std::vector<ScalarDataPoint>{};
            if (ended) break;
            rows.clear();
            firstInterval = 0;
            knots = read(chunkSize);
        }
    }
    forward.close();
    if (replay) {
        replay.reset();
        std::filesystem::remove(pending);
    }
    solve_backwards(consumed, chunkSize, previous, beforeLast, rules.right, directory);
}

static void validate_fit(const CubicSplines::BoundaryConditions& boundaries, std::size_t chunkIntervals) {
    if (!boundaries.left || !boundaries.right)
        throw std::invalid_argument("Both spline endpoint rules are required");
    if (!chunkIntervals) throw std::invalid_argument("Spline chunk size must be positive");
}

std::unique_ptr<SplineCoefficients> CubicSplines::fit_stream(Streamable<ScalarDataPoint>& source,
                                                             const BoundaryConditions& boundaries,
                                                             std::size_t chunkIntervals) {
    validate_fit(boundaries, chunkIntervals);
    auto work = scratch_files::create_directory(std::filesystem::temp_directory_path());
    fit_on_disk(source, chunkIntervals, boundaries, *work);
    std::filesystem::remove(*work / "rows");
    const auto path = *work / "coefficients";
    return std::make_unique<SplineCoefficients>(path, std::move(work));
}

CubicSplines::CubicSplines(DataSet& data, BoundaryConditions boundaries, std::size_t chunkIntervals)
    : dataSet(data), boundaries(std::move(boundaries)), chunkIntervals(chunkIntervals) {
    validate_fit(this->boundaries, chunkIntervals);
    compute_coefficients();
}

CubicSplines::BoundaryRule CubicSplines::prescribed_slope(double value) {
    return LocalBoundaryRule{1, [value](const BoundaryContext& geometry) -> BoundaryEquation {
        const double difference = geometry.end == End::left ? geometry.slope - value : value - geometry.slope;
        return {2, 1, 0, 6 * difference / geometry.width};
    }};
}

CubicSplines::BoundaryRule CubicSplines::prescribed_curvature(double value) {
    return LocalBoundaryRule{1, [value](const BoundaryContext&) -> BoundaryEquation { return {1, 0, 0, value}; }};
}

CubicSplines::BoundaryRule CubicSplines::not_a_knot() {
    return LocalBoundaryRule{2, [](const BoundaryContext& geometry) -> BoundaryEquation {
        if (geometry.intervals < 2)
            throw std::invalid_argument("A single not-a-knot boundary needs at least three knots");
        const double ratio = geometry.width / geometry.nextWidth;
        return {1, -(1 + ratio), ratio, 0};
    }};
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
    return {LocalBoundaryRule{3, rule}, LocalBoundaryRule{3, rule}};
}

void CubicSplines::compute_coefficients() {
    if (auto stream = dynamic_cast<Streamable<ScalarDataPoint>*>(&dataSet)) {
        if (auto disk = dynamic_cast<DiskDataSet*>(&dataSet)) disk->rewind();
        file = fit_stream(*stream, boundaries, chunkIntervals);
        polynomials.clear();
    } else {
        const auto knots = dataSet.size();
        if (knots < 2) throw std::invalid_argument("Cubic splines require at least two selected knots");
        const std::size_t intervals = knots - 1;
        const auto left = boundary_equation(dataSet, intervals, End::left, boundaries.left);
        std::vector<SplineRow> rows;
        rows.reserve(intervals);
        auto a = dataSet.get_point(1);
        rows.push_back(first_row(dataSet.get_point(0), a, left));
        for (std::size_t i = 2; i < knots; ++i) {
            auto b = dataSet.get_point(i);
            rows.push_back(forward_step(a, b, rows.back()));
            a = b;
        }
        const auto beforeLast = intervals > 1 ? rows[intervals - 2] : SplineRow{};
        const auto right = boundary_equation(dataSet, intervals, End::right, boundaries.right);
        double curvature = final_curvature(rows.back(), beforeLast, right);
        double nextCurvature = 0;
        std::vector<SplinePolynomial> result(intervals);
        for (std::size_t i = intervals; i-- > 0; )
            result[i] = backward_step(rows[i], curvature, nextCurvature);
        polynomials = std::move(result);
    }
}

ScalarDataPoint CubicSplines::compute(double x) {
    const auto lastKnot = dataSet.size() - 1;
    const auto domain = dataSet.get_bounds();
    const auto left = dataSet.interval_index(std::clamp(x, domain.leftBound().x(), domain.rightBound().x()));
    const auto knot = dataSet.get_point(left);
    if (x == knot.x()) return knot;
    if (left + 1 == lastKnot) {
        auto last = dataSet.get_point(lastKnot);
        if (x == last.x()) return last;
    }
    return evaluate_interval(x, left, knot);
}

std::function<ScalarDataPoint(double)> CubicSplines::ordered_evaluator(double firstX) {
    const auto domain = dataSet.get_bounds();
    const auto index = dataSet.interval_index(std::clamp(firstX, domain.leftBound().x(), domain.rightBound().x()));
    return [this, index = index, last = dataSet.size() - 1, left = dataSet.get_point(index),
            right = dataSet.get_point(index + 1), previous = firstX](double x) mutable -> ScalarDataPoint {
        if (!std::isfinite(x) || x < previous)
        previous = x;
        while (x > right.x() && index + 1 < last) {
            ++index;
            left = right;
            right = dataSet.get_point(index + 1);
        }
        if (x == left.x()) return left;
        if (x == right.x()) return right;
        return evaluate_interval(x, index, left);
    };
}

ScalarDataPoint CubicSplines::evaluate_interval(double x, std::size_t left, ScalarDataPoint knot) {
    if (file && (left < firstPolynomial || left - firstPolynomial >= polynomials.size())) {
        const auto first = left - left % chunkIntervals;
        file->seek_interval(first);
        polynomials = file->chunk_streamer(chunkIntervals);
        firstPolynomial = first;
    }
    const auto& p = polynomials.at(left - firstPolynomial);
    const double t = x - knot.x();
    return {x, ((p.data()[3]*t + p.data()[2])*t + p.data()[1])*t + p.data()[0]};
}

void CubicSplines::write_coefficients(std::ostream& output) const {
    output << "x_left,x_right,a,b,c,d\n";
    double left = dataSet.get_point(0).x();
    auto row = [&](std::size_t i, const SplinePolynomial& p) {
        const double right = dataSet.get_point(i + 1).x();
        output << left << ',' << right;
        for (std::size_t j = 0; j < p.num_elements; ++j) output << ',' << p.data()[j];
        output << '\n';
        left = right;
    };
    if (file) {
        file->rewind();
        for (std::size_t first = 0; first < file->size(); ) {
            auto block = file->chunk_streamer(chunkIntervals);
            for (const auto& p : block) row(first++, p);
        }
    } else {
        for (std::size_t i = 0; i < polynomials.size(); ++i) row(i, polynomials[i]);
    }
}

CubicSplines::~CubicSplines() = default;
