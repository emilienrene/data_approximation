/// @file src/basis/lagrange_basis.cc
/* -------------------------------------------------------------------------- */
#include "basis/lagrange_basis.hh"
#include <stdexcept>

/* -------------------------------------------------------------------------- */

std::vector<double> LagrangeBasis::evaluate_basis(double x) {
    const auto bounds = dataSet.get_bounds();
    if (!(bounds.leftBound().x() <= x && x <= bounds.rightBound().x()))
        throw std::out_of_range("Query outside selected knots");

    const auto n = dataSet.size();
    std::vector<double> values(n);
    for (std::size_t i = 0; i < n; ++i) {
        if (x == dataSet.get_point(i).x()) {
            values[i] = 1.0;
            return values;
        }
    }
    for (std::size_t i = 0; i < n; ++i) {
        const long double xi = dataSet.get_point(i).x();
        long double product = 1.0L;
        for (std::size_t j = 0; j < n; ++j) {
            if (j == i) continue;
            const long double xj = dataSet.get_point(j).x();
            product *= (x - xj) / (xi - xj);
        }
        values[i] = static_cast<double>(product);
    }
    return values;
}

/* -------------------------------------------------------------------------- */
