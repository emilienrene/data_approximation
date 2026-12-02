#include "spline_coefficients.hh"
#include <algorithm>
#include <stdexcept>

SplinePolynomial SplineCoefficients::at(std::size_t index) const {
    SplinePolynomial polynomial;
    fileReader.read(index, 1, &polynomial);
    return polynomial;
}

std::vector<SplinePolynomial> SplineCoefficients::chunk_streamer(std::size_t count) {
    if (!count) throw std::invalid_argument("Chunk size must be positive");
    std::vector<SplinePolynomial> result(std::min(count, size() - cursor));
    fileReader.read(cursor, result.size(), result.data());
    cursor += result.size();
    return result;
}
