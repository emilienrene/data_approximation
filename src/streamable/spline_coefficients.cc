#include "spline_coefficients.hh"
#include <algorithm>
#include <stdexcept>

SplineCoefficients::SplineCoefficients(const std::filesystem::path& filePath)
    : reader(filePath, sizeof(SplinePolynomial)) {}

SplinePolynomial SplineCoefficients::at(std::size_t index) const {
    SplinePolynomial polynomial;
    reader.read_records(index, 1, &polynomial);
    return polynomial;
}

std::vector<SplinePolynomial> SplineCoefficients::read_intervals(std::size_t first, std::size_t count) const {
    if (first > size()) throw std::out_of_range("Polynomial interval index");
    std::vector<SplinePolynomial> result(std::min(count, size() - first));
    reader.read_records(first, result.size(), result.data());
    return result;
}
