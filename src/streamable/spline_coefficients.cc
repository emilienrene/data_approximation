/// @file src/streamable/spline_coefficients.cc
/* -------------------------------------------------------------------------- */
#include "streamable/spline_coefficients.hh"
#include <algorithm>
#include <stdexcept>

/* -------------------------------------------------------------------------- */

SplineCoefficients::SplineCoefficients(const std::filesystem::path& filePath)
    : reader(filePath, sizeof(SplinePolynomial)) {}

/* -------------------------------------------------------------------------- */

SplinePolynomial SplineCoefficients::at(std::size_t index) const {
    SplinePolynomial polynomial;
    reader.read_records(index, 1, &polynomial);
    return polynomial;
}

/* -------------------------------------------------------------------------- */

std::vector<SplinePolynomial> SplineCoefficients::read_intervals(std::size_t first, std::size_t count) const {
    if (first > size()) throw std::out_of_range("Polynomial interval index");
    std::vector<SplinePolynomial> result(std::min(count, size() - first));
    reader.read_records(first, result.size(), result.data());
    return result;
}

/* -------------------------------------------------------------------------- */

std::vector<SplinePolynomial> SplineCoefficients::chunk_streamer(std::size_t count) {
    if (!count) throw std::invalid_argument("Chunk size must be positive");
    count = std::min(count, interval_count() - nextInterval);
    auto block = read_intervals(nextInterval, count);
    nextInterval += count;
    return block;
}

/* -------------------------------------------------------------------------- */

std::size_t SplineCoefficients::size() const { return reader.record_count(); }

/* -------------------------------------------------------------------------- */

std::size_t SplineCoefficients::interval_count() const { return size(); }

/* -------------------------------------------------------------------------- */

void SplineCoefficients::rewind() { nextInterval = 0; }

/* -------------------------------------------------------------------------- */
