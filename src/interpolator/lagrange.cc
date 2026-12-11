/// @file src/interpolator/lagrange.cc
/* -------------------------------------------------------------------------- */
#include <ostream>
#include "interpolator/lagrange.hh"
#include <stdexcept>

/* -------------------------------------------------------------------------- */

Lagrange::Lagrange(RAMDataSet& data) : dataSet(data), basis(data) {
    compute_coefficients();
}

/* -------------------------------------------------------------------------- */

void Lagrange::compute_coefficients() {
    if (!dataSet.size()) throw std::invalid_argument("Lagrange interpolation requires a sample");
    coefficients.resize(dataSet.size());
    for (std::size_t i = 0; i < coefficients.size(); ++i)
        coefficients[i] = dataSet.get_point(i).y();
}

/* -------------------------------------------------------------------------- */

DataPoint Lagrange::compute(double x) {
    const auto values = basis.evaluate_basis(x);
    long double result = 0.0L;
    for (std::size_t i = 0; i < values.size(); ++i)
        result += static_cast<long double>(values[i]) * coefficients[i];
    return {x, static_cast<double>(result)};
}

/* -------------------------------------------------------------------------- */

void Lagrange::write_coefficients(std::ostream& output) const {
    output << "x,coefficient\n";
    for (std::size_t i = 0; i < coefficients.size(); ++i)
        output << dataSet.get_point(i).x() << ',' << coefficients[i] << '\n';
}

/* -------------------------------------------------------------------------- */
