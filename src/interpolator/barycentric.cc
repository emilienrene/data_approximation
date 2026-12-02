#include "barycentric.hh"
#include "../basis/barycentric_basis.hh"
#include "../types/data_point.hh"

#include <iostream>
#include <stdexcept>

/* -------------------------------------------------------------------------- */

DataPoint Barycentric::compute(double x)
{
    std::vector<double> values = basis.evaluate_basis(x);

    if (values.size() != coefficients.size()) {
        throw std::runtime_error("Basis and coefficient counts do not match.");
    }

    double y = 0.0;
    for (std::size_t i = 0; i < coefficients.size(); ++i) {
        y += coefficients[i] * values[i];
    }
    return DataPoint{x, y};
}

/* -------------------------------------------------------------------------- */

void Barycentric::compute_coefficients(DataPoint leftBound, DataPoint rightBound)
{
    if (leftBound.x > rightBound.x) {
        throw std::invalid_argument("Left bound must not exceed right bound.");
    }

    std::vector<double> nodes;
    nodes.push_back(leftBound.y);
    double current = leftBound.x;

    while (current < rightBound.x) {
        Interval interval = dataSet.get_sample_interval(current);
        DataPoint next = interval.rightBound;

        if (next.x <= current) {
            throw std::runtime_error("Dataset traversal did not advance.");
        }
        if (next.x > rightBound.x) {
            std::cerr << "Right bound is not a sample; stopping at previous point.\n";
            break;
        }

        nodes.push_back(next.y);
        current = next.x;
    }
    coefficients = std::move(nodes);
}

/* -------------------------------------------------------------------------- */

Barycentric::Barycentric(DataSet& data, DataPoint left, DataPoint right)
    : Interpolator(data), basis(dataSet, left, right)
{
    compute_coefficients(left, right);
}

/* -------------------------------------------------------------------------- */
