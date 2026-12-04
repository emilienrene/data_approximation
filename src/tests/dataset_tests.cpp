#include "data_loader.hh"
#include "data_set/disk_data_set.hh"
#include "data_set/r_a_m_data_set.hh"
#include "interpolator/barycentric.hh"
#include "interpolator/lagrange.hh"
#include "interpolator/cubic_splines/second_order_derivative_ends.hh"
#include "point_parser/binary_parser.hh"
#include "streamable/spline_coefficients.hh"
#include <sstream>

namespace {
void check(bool ok) {
    if (!ok) throw std::runtime_error("Dataset test failed");
}

template<class Exception, class F> void rejects(F operation) {
    try { operation(); } catch (const Exception&) { return; }
    throw std::runtime_error("Expected exception");
}

static_assert(!std::is_constructible_v<Lagrange, DiskDataSet&, double>);
static_assert(!std::is_constructible_v<Barycentric, DiskDataSet&, DataPoint, DataPoint>);

void check_methods(RAMDataSet& data) {
    auto bounds = data.get_bounds();
    Barycentric bary(data, bounds.leftBound, bounds.rightBound);
    Lagrange linear(data, 1);
    CubicSplines natural(data);
    SecondOrderDerivativeEnds quadratic(data, 2, 2);
    check(std::abs(bary.compute(1.5).y - 2.25) < 1e-10);
    check(std::abs(quadratic.compute(1.5).y - 2.25) < 1e-10);
    check(linear.compute(1.5).y == 2.5);
    check(std::abs(natural.compute(1.5).y - 2.2) < 1e-10);
    check(natural.compute(3).y == 9 && bary.compute(2).y == 4);
    rejects<std::out_of_range>([&] { linear.compute(-1); });
}
}

int main() {
    TemporaryDirectory tmp(std::filesystem::temp_directory_path());
    auto csv = tmp.path / "input.csv";
    const std::string original = "2,4\n\n0,0\n3,9\n1,1\n";
    std::ofstream(csv) << original;
    DataLoader loader(csv, 1);
    DataLoader again(csv, 8);
    check(loader.binary_path() != again.binary_path());
    std::ifstream input(csv);
    check(std::string(std::istreambuf_iterator<char>(input), {}) == original);
    auto splineData = loader.get_spline_data();
    auto* disk = dynamic_cast<DiskDataSet*>(splineData.get());
    check(disk && disk->intervals_per_block() == 1);
    check(dynamic_cast<RAMDataSet*>(again.get_spline_data().get()));
    rejects<std::length_error>([&] { loader.get_data(); });
    check_methods(*again.get_data());
    CubicSplines natural(*disk);
    check(std::abs(natural.compute(1.5).y - 2.2) < 1e-10);
    auto left = disk->read_intervals(0, 2);
    auto right = disk->read_intervals(2, 2);
    check(left.size() == 3 && right.size() == 2 && left.back().x == right.front().x);
    check(disk->read_intervals(3, 2).empty());
    auto slice = loader.get_spline_data({{0.5,0},{2.5,0}});
    check(slice->size() == 2 && slice->get_point(0).x == 1 && slice->get_point(1).x == 2);
    check(loader.get_data({{4,0},{5,0}})->size() == 0);
    auto single = loader.get_data({{1,0},{1,0}});
    check(dynamic_cast<RAMDataSet*>(single.get()) && Lagrange(*single, 1).compute(1).y == 1);
    DataLoader binary(loader.binary_path(), 4);
    check_methods(*binary.get_data());

    auto text = tmp.path / "input.txt";
    std::ofstream(text) << "3 9\n1 1\n3 7\n";
    rejects<std::invalid_argument>([&] { DataLoader duplicate(text, 1); });
    std::ofstream(text) << "1 2 unexpected\n";
    rejects<std::runtime_error>([&] { DataLoader malformed(text); });
    std::istringstream truncated("abc");
    BinaryParser parser(truncated);
    rejects<std::runtime_error>([&] { parser.readNext(); });

    // Build and reuse barycentric weights in RAM.
    std::ofstream line(text);
    for (int i = 0; i < 600; ++i) line << i << ' ' << 2*i+1 << '\n';
    line.close();
    DataLoader linearSamples(text, 600);
    auto all = linearSamples.get_data();
    Barycentric global(*all, all->get_point(0), all->get_point(599));
    for (double x : {299.25, 299.75}) check(std::abs(global.compute(x).y - (2*x+1)) < 1e-8);
    global.compute_coefficients(all->get_point(400), all->get_point(450));
    check(std::abs(global.compute(425.5).y - 852) < 1e-8);

    auto coefficientFile = tmp.path / "spline.bin";
    SplinePolynomial polynomials[] = {{1,2,3,4}, {5,6,7,8}};
    std::ofstream(coefficientFile, std::ios::binary)
        .write(reinterpret_cast<const char*>(polynomials), sizeof(polynomials));
    SplineCoefficients coefficients(coefficientFile);
    check(coefficients.chunk_streamer(1).front() == polynomials[0]);
    check(coefficients.at(0) == polynomials[0]);
    check(coefficients.chunk_streamer(3).front() == polynomials[1]);
    check(coefficients.chunk_streamer().empty());
    Streamable<SplinePolynomial>& stream = coefficients;
    stream.rewind();
    check(stream.chunk_streamer().front() == polynomials[0]);

    // Cross forward and reverse spline block boundaries on unevenly spaced knots.
    std::ofstream knots(text);
    for (int i = 4101; i >= 0; --i) {
        long long x = i*2 + i%2;
        knots << x << ' ' << x*x << '\n';
    }
    knots.close();
    DataLoader large(text, 128);
    auto data = large.get_spline_data();
    SecondOrderDerivativeEnds spline(*data, 2, 2);
    for (double x : {0.25, 255.5, 256.5, 8192.5})
        check(std::abs(spline.compute(x).y - x*x) < 1e-7);
}
