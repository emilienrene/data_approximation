/// @file src/streamable/tests/spline_coefficients_test.cpp
/* -------------------------------------------------------------------------- */
#include "streamable/spline_coefficients.hh"
#include "streamable/temporary_directory.hh"
#include "tests/test_support.hh"

/* -------------------------------------------------------------------------- */

int main() {
    auto tmp = scratch_files::create_directory(std::filesystem::temp_directory_path());
    auto path = *tmp / "coefficients.bin";
    SplinePolynomial values[] = {{1,2,3,4},{5,6,7,8}};
    std::ofstream(path, std::ios::binary).write(reinterpret_cast<const char*>(values), sizeof(values));
    SplineCoefficients coefficients(path);
    Streamable<SplinePolynomial>& stream = coefficients;
    assert(stream.chunk_streamer(1).front() == values[0]);
    assert(coefficients.at(0) == values[0]);
    assert(stream.chunk_streamer(3).front() == values[1]);
    assert(stream.chunk_streamer().empty());
    stream.rewind();
    assert(stream.chunk_streamer().front() == values[0]);
    TestSupport::throws<std::out_of_range>([&] { coefficients.at(2); });
    TestSupport::throws<std::invalid_argument>([&] { stream.chunk_streamer(0); });

    auto largePath = *tmp / "large.bin";
    constexpr std::size_t count = 2000000;
    std::ofstream large(largePath, std::ios::binary);
    large.seekp((count - 1) * sizeof(SplinePolynomial));
    large.write(reinterpret_cast<const char*>(&values[1]), sizeof(SplinePolynomial));
    large.close();
    SplineCoefficients many(largePath);
    assert(many.size() == count && many.at(count - 1) == values[1]);
    assert(many.chunk_streamer(2).size() == 2);
}

/* -------------------------------------------------------------------------- */
