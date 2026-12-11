#include "interpolator/tests/cubic_splines_test.hh"
#include "data_loader.hh"
#include "data_set/r_a_m_data_set.hh"
#include "interpolator/cubic_splines/cubic_splines.hh"
#include "streamable/temporary_directory.hh"
#include <fstream>
#include <sstream>
#include <utility>

void CubicSplinesTest::boundary_dispatch_and_quadratic() {
    TestDataSet data{{0, 0}, {1, 1}, {3, 9}, {4, 16}};
    CubicSplines spline(data, {CubicSplines::prescribed_curvature(2),
                               CubicSplines::prescribed_curvature(2)});
    for (double x : {0.0, 0.5, 1.0, 2.0, 3.0, 3.5, 4.0}) {
        ScalarDataPoint value = spline.compute(x);
        TestSupport::near(value.x(), x);
        TestSupport::near(value.y(), x*x);
    }
}

void CubicSplinesTest::nonzero_interval_origin() {
    TestDataSet data{{2, 4}, {3, 9}, {6, 36}};
    CubicSplines spline(data, {CubicSplines::prescribed_curvature(2),
                               CubicSplines::prescribed_curvature(2)});
    TestSupport::near(spline.compute(5).y(), 25);
    TestSupport::near(spline.compute(2.5).y(), 6.25);
    TestSupport::near(spline.compute(6).y(), 36);
}


using Conditions = CubicSplines::BoundaryConditions;

static std::array<double, 3> endpoint_jet(CubicSplines& spline, double x, double step) {
    const auto a = spline.compute(x + step).y();
    const auto b = spline.compute(x + 2*step).y();
    const auto c = spline.compute(x + 3*step).y();
    const auto d = spline.compute(x + 4*step).y();
    return {4*a - 6*b + 4*c - d,
            (-26*a + 57*b - 42*c + 11*d)/(6*step),
            (3*a - 8*b + 7*c - 2*d)/(step*step)};
}

static void check_clamped_chunks(const std::filesystem::path& path) {
    std::ofstream(path) << "-1 25\n0 0\n0.5 2\n2 -1\n3 4\n5 0\n6 2\n7 35\n";
    DataLoader loader(path, 2);

    auto data = loader.get_spline_data({{-0.5,0},{6.5,0}});
    assert(data->size() == 6);
    for (std::size_t chunk : {1, 2, 4, 64}) {
        CubicSplines spline(*data, Conditions::clamped(), chunk);
        for (std::size_t i = 0; i < data->size(); ++i) {
            auto p = data->get_point(i);
            assert(spline.compute(p.x()).y() == p.y());
            if (i == 0 || i + 1 == data->size()) {
                auto jet = endpoint_jet(spline, p.x(), i == 0 ? 0.1 : -0.1);
                TestSupport::near(jet[0], p.y());
                TestSupport::near(jet[1], 0.0, 1e-10);
            } else {
                auto left = endpoint_jet(spline, p.x(), -0.1);
                auto right = endpoint_jet(spline, p.x(), 0.1);
                TestSupport::near(left[0], p.y());
                for (std::size_t order = 0; order <= 2; ++order)
                    TestSupport::near(left[order], right[order], 1e-9);
            }
        }

        auto pair = loader.get_spline_data({{0,0}, {0.5,0}});
        CubicSplines twoKnots(*pair, Conditions::clamped(), chunk);
        TestSupport::near(twoKnots.compute(0.125).y(), 0.3125);
    }
}

static void check_boundary_rules(const std::filesystem::path& path) {
    auto cubic = [](double x) { return x*x*x + 2*x + 1; };
    std::ofstream input(path);
    for (double x : {0.0, 0.5, 1.0, 3.0, 5.0}) input << x << ' ' << cubic(x) << '\n';
    input.close();

    for (std::size_t capacity : {1, 10}) {
        DataLoader loader(path, capacity);
        auto data = loader.get_spline_data({{0,0},{5,0}});
        for (std::size_t chunk : {1, 2, 8}) {
            CubicSplines notAKnot(*data, Conditions::not_a_knot(), chunk);
            CubicSplines mixed(*data, {CubicSplines::prescribed_slope(2),
                               [](const CubicSplines::BoundaryContext&) {
                                   return CubicSplines::BoundaryEquation{1, 0, 0, 30};
                               }}, chunk);
            for (double x : {0.25, 0.75, 2.0, 4.0}) {
                TestSupport::near(notAKnot.compute(x).y(), cubic(x));
                TestSupport::near(mixed.compute(x).y(), cubic(x));
            }
        }
        auto pair = loader.get_spline_data({{0,0},{0.5,0}});
        CubicSplines line(*pair, Conditions::not_a_knot(), 1);
        TestSupport::near(line.compute(0.25).y(), (cubic(0) + cubic(0.5)) / 2);
        auto triple = loader.get_spline_data({{0,0},{1,0}});
        CubicSplines parabola(*triple, Conditions::not_a_knot(), 1);
        TestSupport::near(parabola.compute(0.25).y(), 1.46875);
        CubicSplines leftNotAKnot(*triple, {CubicSplines::not_a_knot(),
                                          CubicSplines::prescribed_slope(5)}, 1);
        CubicSplines rightNotAKnot(*triple, {CubicSplines::prescribed_slope(2),
                                           CubicSplines::not_a_knot()}, 1);
        TestSupport::near(leftNotAKnot.compute(0.25).y(), cubic(0.25));
        TestSupport::near(rightNotAKnot.compute(0.75).y(), cubic(0.75));
    }
}

class SensorCapture : public Streamable<ScalarDataPoint> {
public:
    explicit SensorCapture(std::vector<ScalarDataPoint> points) : points(std::move(points)) {}

    bool ended = false;
    std::size_t reads = 0;

    std::vector<ScalarDataPoint> chunk_streamer(std::size_t count) override {
        assert(count > 0 && !ended);
        ++reads;
        if (next + 1 >= points.size()) {
            ended = true;
            return {};
        }
        const auto first = next++;
        return {points[first], points[next]};
    }

private:
    std::vector<ScalarDataPoint> points;
    std::size_t next = 0;
};

static void check_unknown_length() {
    const std::vector<ScalarDataPoint> points{{0,0},{1,1},{2,0},{3,1},{4,0}};
    SensorCapture sensor(points);
    auto rules = Conditions::natural();
    rules.right = [&](const CubicSplines::BoundaryContext& endpoint) {
        assert(sensor.ended && endpoint.intervals == 4);
        assert(endpoint.width == 1 && endpoint.nextWidth == 1 && endpoint.slope == -1);
        return CubicSplines::BoundaryEquation{1, 0, 0, 0};
    };
    auto streamed = CubicSplines::fit_stream(sensor, rules, 8);
    assert(sensor.reads == 5 && streamed->size() == 4);
    SensorCapture second(points);
    rules = Conditions::natural();
    rules.left = [&](const CubicSplines::BoundaryContext& endpoint) {
        assert(second.ended && endpoint.intervals == 4);
        return CubicSplines::BoundaryEquation{1, 0, 0, 0};
    };
    auto custom = CubicSplines::fit_stream(second, rules, 1);
    RAMDataSet<> reference(points);
    CubicSplines expected(reference, Conditions::natural());
    for (const auto* fit : {streamed.get(), custom.get()}) {
        for (std::size_t i = 0; i < fit->size(); ++i) {
            const auto p = fit->at(i);
            for (double t : {0.0, 0.25, 0.75, 1.0}) {
                const double y = ((p.data()[3] * t + p.data()[2]) * t + p.data()[1]) * t + p.data()[0];
                TestSupport::near(y, expected.compute(points[i].x() + t).y());
            }
        }
    }
}

static void check_immediate_reduction() {

    for (auto rules : {Conditions::natural(), Conditions::clamped()}) {
        SensorCapture badFirst({{0,0},{0,1},{2,0},{3,1}});
        TestSupport::throws<std::invalid_argument>([&] {
            CubicSplines::fit_stream(badFirst, rules, 1);
        });
        assert(badFirst.reads == 1);
        SensorCapture badSecond({{0,0},{1,1},{1,0},{3,1}});
        TestSupport::throws<std::invalid_argument>([&] {
            CubicSplines::fit_stream(badSecond, rules, 1);
        });
        assert(badSecond.reads == 2);
    }
}

void CubicSplinesTest::streaming() {
    check_unknown_length();
    check_immediate_reduction();
    auto tmp = scratch_files::create_directory(std::filesystem::temp_directory_path());
    auto path = *tmp / "knots.txt";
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
    CubicSplines spline(*data, {CubicSplines::prescribed_curvature(2),
                               CubicSplines::prescribed_curvature(2)});
    for (double x : {0.25, 255.5, 256.5, 8192.5})
        TestSupport::near(spline.compute(x).y(), x*x);

    std::ofstream(path) << "2 4\n0 0\n3 9\n1 1\n";
    DataLoader small(path, 1);
    auto four = small.get_spline_data({{0,0},{3,0}});
    auto& stream = dynamic_cast<Streamable<ScalarDataPoint>&>(*four);
    auto prefix = stream.chunk_streamer(1);
    assert(prefix.size() == 2 && prefix.front().x() == 0);
    CubicSplines natural(*four, Conditions::natural(), 2);
    assert(stream.chunk_streamer(1).empty());
    TestSupport::near(natural.compute(1.5).y(), 2.2);

    RAMDataSet<> ram({{0,0},{1,1},{2,4},{3,9}});
    CubicSplines reference(ram, Conditions::natural());
    std::ostringstream exported, expected;
    natural.write_coefficients(exported);
    reference.write_coefficients(expected);
    assert(exported.str() == expected.str());
    for (double x : {0.25, 0.5, 1.25, 2.25, 2.75, 0.75})
        TestSupport::near(natural.compute(x).y(), reference.compute(x).y());
    auto ordered = natural.ordered_evaluator(0.25);
    for (double x : {0.25, 0.5, 1.0, 1.0, 2.75, 3.0})
        TestSupport::near(ordered(x).y(), reference.compute(x).y());
    TestSupport::near(ordered(3.5).y(), reference.compute(3.5).y());
    auto extended = natural.ordered_evaluator(-1);
    for (double x : {-1.0, -0.5, 0.0, 1.5, 3.0, 3.5, 4.0})
        TestSupport::near(extended(x).y(), reference.compute(x).y());
    TestSupport::near(natural.compute(-0.5).y(), -0.35);
    TestSupport::near(natural.compute(3.5).y(), 11.65);
    TestSupport::throws<std::invalid_argument>([&] { extended(3.0); });
    std::ostringstream repeated;
    natural.write_coefficients(repeated);
    assert(repeated.str() == expected.str());
    natural.compute_coefficients();
    assert(stream.chunk_streamer(1).empty());
    TestSupport::near(natural.compute(1.5).y(), 2.2);
}

void CubicSplinesTest::insufficient_samples() {
    TestDataSet data{{0, 1}};
    bool caught = false;
    try {
        CubicSplines spline(data, CubicSplines::BoundaryConditions::natural());
    } catch (const std::invalid_argument&) {
        caught = true;
    }
    assert(caught);
}

void CubicSplinesTest::smoothness_and_natural_ends() {
    TestDataSet data{{0, 0}, {1, 1}, {2, 0}};
    CubicSplines spline(data, CubicSplines::BoundaryConditions::natural());
    auto f = [&](double x) { return spline.compute(x).y(); };
    const double e = 1e-3;
    double left_first = (3*f(1) - 4*f(1-e) + f(1-2*e)) / (2*e);
    double right_first = (-3*f(1) + 4*f(1+e) - f(1+2*e)) / (2*e);
    TestSupport::near(left_first, right_first, 3e-6);
    double left_second = (2*f(1) - 5*f(1-e) + 4*f(1-2*e) - f(1-3*e)) / (e*e);
    double right_second = (2*f(1) - 5*f(1+e) + 4*f(1+2*e) - f(1+3*e)) / (e*e);
    TestSupport::near(left_second, right_second, 1e-7);
    TestSupport::near(left_second, -3, 1e-7);
    double first_end = (2*f(0) - 5*f(e) + 4*f(2*e) - f(3*e)) / (e*e);
    double last_end = (2*f(2) - 5*f(2-e) + 4*f(2-2*e) - f(2-3*e)) / (e*e);
    TestSupport::near(first_end, 0, 1e-7);
    TestSupport::near(last_end, 0, 1e-7);
}

void CubicSplinesTest::query_bounds() {
    TestDataSet data{{0, 0}, {1, 1}, {2, 0}};
    CubicSplines spline(data, CubicSplines::BoundaryConditions::natural());
    for (double x : {-0.5, 2.5}) {
        TestSupport::near(spline.compute(x).y(), -0.6875);
    }
    TestSupport::near(spline.compute(0.5).y(), 0.6875);
}

void CubicSplinesTest::full_dataset() {
    TestDataSet data{{-1, 100}, {0, 0}, {1, 1}, {2, 0}, {3, 100}};
    CubicSplines spline(data, CubicSplines::BoundaryConditions::natural());
    spline.compute_coefficients();
    for (std::size_t i = 0; i < data.size(); ++i) {
        auto point = data.get_point(i);
        TestSupport::near(spline.compute(point.x()).y(), point.y());
    }
}

void CubicSplinesTest::known_curve() {
    TestDataSet data{{0, 0}, {1, 1}, {2, 0}};
    CubicSplines spline(data, CubicSplines::BoundaryConditions::natural());
    TestSupport::near(spline.compute(0).y(), 0);
    TestSupport::near(spline.compute(1).y(), 1);
    TestSupport::near(spline.compute(2).y(), 0);
    TestSupport::near(spline.compute(0.5).y(), 0.6875);
    TestSupport::near(spline.compute(1.5).y(), 0.6875);
}

void CubicSplinesTest::two_point_line() {
    TestDataSet data{{2, 5}, {6, 13}};
    CubicSplines spline(data, CubicSplines::BoundaryConditions::natural());
    for (double x : {2.0, 3.0, 5.0, 6.0}) {
        TestSupport::near(spline.compute(x).y(), 2*x + 1);
    }
}

void CubicSplinesTest::nonuniform_affine() {
    TestDataSet data{{0, 1}, {0.5, 2}, {2, 5}, {5, 11}};
    CubicSplines spline(data, CubicSplines::BoundaryConditions::natural());
    for (double x : {0.0, 0.25, 0.5, 1.5, 2.0, 4.0, 5.0}) {
        TestSupport::near(spline.compute(x).y(), 2*x + 1);
    }
}