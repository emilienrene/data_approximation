#include "lagrange.hh"
#include <stdexcept>

Lagrange::Lagrange(RAMDataSet& data) : dataSet(data), basis(data) {
    compute_coefficients();
}

void Lagrange::compute_coefficients() {
    if (!dataSet.size()) throw std::invalid_argument("Lagrange interpolation requires a sample");
    coefficients.resize(dataSet.size());
    for (std::size_t i = 0; i < coefficients.size(); ++i)
        coefficients[i] = dataSet.get_point(i).y;
}

DataPoint Lagrange::compute(double x) {
    const auto left = dataSet.interval_index(x);
    if (coefficients.size() == 1) return {x, coefficients.front()};
    const auto values = basis.evaluate_basis(x);
    return {x, coefficients[left] * values[0] + coefficients[left + 1] * values[1]};
}
