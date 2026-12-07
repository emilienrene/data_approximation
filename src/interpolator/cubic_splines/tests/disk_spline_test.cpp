#include "data_loader.hh"
#include "interpolator/cubic_splines/clamped_splines.hh"
#include "interpolator/tests/cubic_splines_test.hh"
#include "interpolator/cubic_splines/natural_splines.hh"
#include "streamable/temporary_directory.hh"
#include <fstream>

// Recover endpoint values and derivatives from four interior values of a cubic.
// Signed steps let the same formulas inspect either side of a junction.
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
    // The loader selects knots 0 through 6 even though the requested bounds fall between knots.
    auto data = loader.get_spline_data({{-0.5,0},{6.5,0}});
    assert(data->size() == 6);
    for (std::size_t chunk : {1, 2, 4, 64}) {
        ClampedSplines spline(*data, chunk);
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
        // Two clamped knots give the cubic smoothstep exactly.
        auto pair = loader.get_spline_data({{0,0}, {0.5,0}});
        ClampedSplines twoKnots(*pair, chunk);
        TestSupport::near(twoKnots.compute(0.125).y(), 0.3125);
    }
}

int main() {
    auto tmp = scratch_files::create_directory(std::filesystem::temp_directory_path());
    auto path = *tmp / "knots.txt";
    check_clamped_chunks(path);
    std::ofstream knots(path);
    for (int i = 4101; i >= 0; --i) {
        long long x = 2*i + i%2;
        knots << x << ' ' << x*x << '\n';
    }
    knots.close();
    DataLoader loader(path, 128);
    auto data = loader.get_spline_data({{0,0},{8203,0}});
    SecondOrderDerivativeEnds spline(*data, 4096, 2.0);
    for (double x : {0.25, 255.5, 256.5, 8192.5})
        TestSupport::near(spline.compute(x).y(), x*x);

    std::ofstream(path) << "2 4\n0 0\n3 9\n1 1\n";
    DataLoader small(path, 1);
    auto four = small.get_spline_data({{0,0},{3,0}});
    NaturalSplines natural(*four);
    TestSupport::near(natural.compute(1.5).y(), 2.2);
}
