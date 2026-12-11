/// @file src/basis/barycentric_basis.cc
/* -------------------------------------------------------------------------- */
#include "basis/barycentric_basis.hh"
#include <algorithm>
#include <cmath>
#include <stdexcept>

/* -------------------------------------------------------------------------- */

BarycentricBasis::BarycentricBasis(DataSet& data)
    : Basis(data) {
    compute_weights();
}

/* -------------------------------------------------------------------------- */

void BarycentricBasis::compute_weights() {
    if (!dataSet.size()) throw std::invalid_argument("Barycentric interpolation requires a sample");
    std::vector<double> coordinates(dataSet.size());
    for (std::size_t i = 0; i < coordinates.size(); ++i)
        coordinates[i] = dataSet.get_point(i).x();
    // Store log(abs(w_i)). Forming the product of hundreds of spacings
    // directly can overflow even when all normalized basis values are small.
    std::vector<long double> logs(coordinates.size());
    for (std::size_t i = 0; i < coordinates.size(); ++i)
        for (std::size_t j = 0; j < coordinates.size(); ++j)
            if (i != j)
                logs[i] -= std::log(std::abs(static_cast<long double>(coordinates[i]) - coordinates[j]));
    nodes.swap(coordinates);
    logWeights.swap(logs);
}

/* -------------------------------------------------------------------------- */

std::vector<double> BarycentricBasis::evaluate_basis(double x) {
    if (!(nodes.front() <= x && x <= nodes.back()))
        throw std::out_of_range("Query outside selected knots");
    std::vector<double> values(nodes.size());
    std::vector<long double> terms(nodes.size());
    for (std::size_t i = 0; i < nodes.size(); ++i) {
        if (x == nodes[i]) {
            values[i] = 1;
            return values;
        }
        terms[i] = logWeights[i] - std::log(std::abs(static_cast<long double>(x) - nodes[i]));
    }
    const auto largest = *std::max_element(terms.begin(), terms.end());
    long double sum = 0;
    for (std::size_t i = 0; i < nodes.size(); ++i) {
        // Sorted nodes give alternating weight signs. A common sign cancels.
        bool negative = (i % 2 != 0) != (x < nodes[i]);
        terms[i] = (negative ? -1 : 1) * std::exp(terms[i] - largest);
        sum += terms[i];
    }
    if (!std::isfinite(sum) || sum == 0) throw std::runtime_error("Singular barycentric evaluation");
    for (std::size_t i = 0; i < nodes.size(); ++i) values[i] = terms[i] / sum;
    return values;
}

/* -------------------------------------------------------------------------- */

long double BarycentricBasis::log_weight(std::size_t i) const { return logWeights.at(i); }

/* -------------------------------------------------------------------------- */
