/// @file src/interpolator/cubic_splines/tests/disk_spline_test.cpp
/* -------------------------------------------------------------------------- */
#include "data_loader.hh"
#include "interpolator/cubic_splines/cubic_splines.hh"
#include "interpolator/cubic_splines/streamable_cubic_splines.hh"
#include <memory>
#include <sstream>
#include "interpolator/tests/cubic_splines_test.hh"
#include "streamable/temporary_directory.hh"
#include <fstream>

using Conditions = CubicSplines::BoundaryConditions;

/* -------------------------------------------------------------------------- */

static std::unique_ptr<Interpolator> make_spline(DataSet& data, Conditions conditions,
                                                 std::size_t chunk = 4096) {
    if (dynamic_cast<Streamable<DataPoint>*>(&data))
        return std::make_unique<StreamableCubicSplines>(data, std::move(conditions), chunk);
    return std::make_unique<CubicSplines>(data, std::move(conditions));
}

// Recover endpoint values and derivatives from four interior values of a cubic.
// Signed steps let the same formulas inspect either side of a junction.
static std::array<double, 3> endpoint_jet(Interpolator& spline, double x, double step) {
    const auto a = spline.compute(x + step).y();
    const auto b = spline.compute(x + 2*step).y();
    const auto c = spline.compute(x + 3*step).y();
    const auto d = spline.compute(x + 4*step).y();
    return {4*a - 6*b + 4*c - d,
            (-26*a + 57*b - 42*c + 11*d)/(6*step),
            (3*a - 8*b + 7*c - 2*d)/(step*step)};
}

/* -------------------------------------------------------------------------- */

static void check_clamped_chunks(const std::filesystem::path& path) {
    std::ofstream(path) << "-1 25\n0 0\n0.5 2\n2 -1\n3 4\n5 0\n6 2\n7 35\n";
    DataLoader loader(path, 2);
    // The loader selects knots 0 through 6 even though the requested bounds fall between knots.
    auto data = loader.get_spline_data({{-0.5,0},{6.5,0}});
    assert(data->size() == 6);
    for (std::size_t chunk : {1, 2, 4, 64}) {
        auto spline = make_spline(*data, Conditions::clamped(), chunk);
        for (std::size_t i = 0; i < data->size(); ++i) {
            auto p = data->get_point(i);
            assert(spline->compute(p.x()).y() == p.y());
            if (i == 0 || i + 1 == data->size()) {
                auto jet = endpoint_jet(*spline, p.x(), i == 0 ? 0.1 : -0.1);
                TestSupport::near(jet[0], p.y());
                TestSupport::near(jet[1], 0.0, 1e-10);
            } else {
                auto left = endpoint_jet(*spline, p.x(), -0.1);
                auto right = endpoint_jet(*spline, p.x(), 0.1);
                TestSupport::near(left[0], p.y());
                for (std::size_t order = 0; order <= 2; ++order)
                    TestSupport::near(left[order], right[order], 1e-9);
            }
        }
        // Two clamped knots give the cubic smoothstep exactly.
        auto pair = loader.get_spline_data({{0,0}, {0.5,0}});
        auto twoKnots = make_spline(*pair, Conditions::clamped(), chunk);
        TestSupport::near(twoKnots->compute(0.125).y(), 0.3125);
    }
}

/* -------------------------------------------------------------------------- */

static void check_boundary_rules(const std::filesystem::path& path) {
    auto cubic = [](double x) { return x*x*x + 2*x + 1; };
    std::ofstream input(path);
    for (double x : {0.0, 0.5, 1.0, 3.0, 5.0}) input << x << ' ' << cubic(x) << '\n';
    input.close();

    for (std::size_t capacity : {1, 10}) {
        DataLoader loader(path, capacity);
        auto data = loader.get_spline_data({{0,0},{5,0}});
        for (std::size_t chunk : {1, 2, 8}) {
            auto notAKnot = make_spline(*data, Conditions::not_a_knot(), chunk);
            auto mixed = make_spline(*data, {CubicSplines::prescribed_slope(2),
                               [](const CubicSplines::BoundaryContext&) {
                                   return CubicSplines::BoundaryEquation{1, 0, 0, 30};
                               }}, chunk);
            for (double x : {0.25, 0.75, 2.0, 4.0}) {
                TestSupport::near(notAKnot->compute(x).y(), cubic(x));
                TestSupport::near(mixed->compute(x).y(), cubic(x));
            }
        }
        auto pair = loader.get_spline_data({{0,0},{0.5,0}});
        auto line = make_spline(*pair, Conditions::not_a_knot(), 1);
        TestSupport::near(line->compute(0.25).y(), (cubic(0) + cubic(0.5)) / 2);
        auto triple = loader.get_spline_data({{0,0},{1,0}});
        auto parabola = make_spline(*triple, Conditions::not_a_knot(), 1);
        TestSupport::near(parabola->compute(0.25).y(), 1.46875);
        auto leftNotAKnot = make_spline(*triple, {CubicSplines::not_a_knot(),
                                          CubicSplines::prescribed_slope(5)}, 1);
        auto rightNotAKnot = make_spline(*triple, {CubicSplines::prescribed_slope(2),
                                           CubicSplines::not_a_knot()}, 1);
        TestSupport::near(leftNotAKnot->compute(0.25).y(), cubic(0.25));
        TestSupport::near(rightNotAKnot->compute(0.75).y(), cubic(0.75));
    }
}

/* -------------------------------------------------------------------------- */

static void check_solver_parity(const std::filesystem::path& path) {
    std::ofstream(path) << "0 1\n0.5 -2\n1.5 3\n2 0\n4 2\n7 -1\n";
    DataLoader loader(path, 1);
    auto data = loader.get_spline_data({{0, 0}, {7, 0}}, 2);
    for (auto boundaries : {Conditions::natural(), Conditions::clamped(1, -2),
                            Conditions::not_a_knot(),
                            Conditions{CubicSplines::prescribed_curvature(2), CubicSplines::prescribed_slope(1)}}) {
        CubicSplines regular(*data, boundaries);
        for (std::size_t chunk : {1, 2, 3, 64}) {
            StreamableCubicSplines streamed(*data, boundaries, chunk);
            for (double x : {0.0, 0.25, 0.5, 1.0, 1.5, 1.75, 2.0, 3.0, 4.0, 5.5, 7.0})
                TestSupport::near(streamed.compute(x).y(), regular.compute(x).y(), 1e-10);
            streamed.compute_coefficients();
            TestSupport::near(streamed.compute(3).y(), regular.compute(3).y(), 1e-10);
            std::ostringstream ramCSV, diskCSV;
            ramCSV.precision(17); diskCSV.precision(17);
            regular.write_coefficients(ramCSV);
            streamed.write_coefficients(diskCSV);
            std::istringstream a(ramCSV.str()), b(diskCSV.str());
            std::string left, right;
            std::getline(a, left); std::getline(b, right);
            assert(left == right);
            while (std::getline(a, left)) {
                assert(bool(std::getline(b, right)));
                std::replace(left.begin(), left.end(), ',', ' ');
                std::replace(right.begin(), right.end(), ',', ' ');
                std::istringstream la(left), lb(right);
                for (int i = 0; i < 6; ++i) {
                    double x, y;
                    assert(bool(la >> x) && bool(lb >> y));
                    TestSupport::near(x, y, 1e-10);
                }
            }
            assert(!std::getline(b, right));
        }
    }
}

/* -------------------------------------------------------------------------- */

int main() {
    auto tmp = scratch_files::create_directory(std::filesystem::temp_directory_path());
    auto path = *tmp / "knots.txt";
    check_solver_parity(path);
    check_clamped_chunks(path);
    check_boundary_rules(path);
    std::ofstream knots(path);
    for (int i = 4101; i >= 0; --i) {
        long long x = 2*i + i%2;
        knots << x << ' ' << x*x << '\n';
    }
    knots.close();
    DataLoader loader(path, 128);
    auto data = loader.get_spline_data({{0,0},{8203,0}});
    auto spline = make_spline(*data, {CubicSplines::prescribed_curvature(2),
                               CubicSplines::prescribed_curvature(2)});
    for (double x : {0.25, 255.5, 256.5, 8192.5})
        TestSupport::near(spline->compute(x).y(), x*x);

    std::ofstream(path) << "2 4\n0 0\n3 9\n1 1\n";
    DataLoader small(path, 1);
    auto four = small.get_spline_data({{0,0},{3,0}});
    auto natural = make_spline(*four, Conditions::natural());
    TestSupport::near(natural->compute(1.5).y(), 2.2);
}

/* -------------------------------------------------------------------------- */
