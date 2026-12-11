#include "streamable/tests/spline_coefficients_test.hh"
#include "streamable/spline_coefficients.hh"
#include "streamable/temporary_directory.hh"
#include "tests/test_support.hh"

void SplineCoefficientsTest::run() {
    auto tmp = scratch_files::create_directory(std::filesystem::temp_directory_path());
    auto path = *tmp / "coefficients.bin";
    SplinePolynomial values[] = {SplinePolynomial{{1,2,3,4}}, SplinePolynomial{{5,6,7,8}}};
    std::ofstream file(path, std::ios::binary);
    BinaryParser<SplinePolynomial>::write_records(file, values, 2);
    file.close();
    SplineCoefficients coefficients(path);
    Streamable<SplinePolynomial>& stream = coefficients;
    assert(TestSupport::same_fields(stream.chunk_streamer(1).front(), values[0]));
    assert(TestSupport::same_fields(coefficients.at(0), values[0]));
    assert(TestSupport::same_fields(stream.chunk_streamer(3).front(), values[1]));
    assert(stream.chunk_streamer().empty());
    coefficients.rewind();
    assert(TestSupport::same_fields(stream.chunk_streamer().front(), values[0]));
    TestSupport::throws<std::out_of_range>([&] { coefficients.at(2); });
    TestSupport::throws<std::invalid_argument>([&] { stream.chunk_streamer(0); });

    auto largePath = *tmp / "large.bin";
    constexpr std::size_t count = 2000000;
    std::ofstream large(largePath, std::ios::binary);
    large.seekp((count - 1) * (SplinePolynomial::num_elements * sizeof(double)));
    large.write(reinterpret_cast<const char*>(values[1].data()), (SplinePolynomial::num_elements * sizeof(double)));
    large.close();
    SplineCoefficients many(largePath);
    assert(many.size() == count && TestSupport::same_fields(many.at(count - 1), values[1]));
    assert(many.chunk_streamer(2).size() == 2);
}