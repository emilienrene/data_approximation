#include "barycentric_basis.hh"
#include <iostream>
#include <stdexcept>
#include <vector>

/* -------------------------------------------------------------------------- */

std::vector<double> BarycentricBasis::evaluate_basis(double x)
{
    std::vector<double> nodes;
    nodes.push_back(leftBound.x);

    double current = leftBound.x;

    while (current < rightBound.x) {
        Interval interval = dataSet.get_sample_interval(current);
        double next = interval.rightBound.x;

        if (next <= current) {
            throw std::runtime_error("Dataset traversal did not advance.");
        }

        if (next > rightBound.x) {
            std::cerr << "Right bound is not a sample; stopping at previous point.\n";
            break;
        }

        nodes.push_back(next);
        current = next;

    }

    const std::size_t n = nodes.size();
    std::vector<double> basis(n, 0.0);

    for (std::size_t i = 0; i < n; ++i) {
        if (x == nodes[i]) {
            basis[i] = 1.0;
            return basis;
        }
    }

    double denominator = 0.0;

    for (std::size_t i = 0; i < n; ++i) {
        double weight = 1.0;

        for (std::size_t j = 0; j < n; ++j) {
            if (j != i) {
                weight /= nodes[i] - nodes[j];
            }
        }

        basis[i] = weight / (x - nodes[i]);
        denominator += basis[i];
    }

    for (double& value : basis) {
        value /= denominator;
    }

    return basis;
}

BarycentricBasis::BarycentricBasis(
    DataSet& data, DataPoint left, DataPoint right)
    : Basis(data), leftBound(left), rightBound(right)
{
}

/* --------------------------------------------------------------------------- */
