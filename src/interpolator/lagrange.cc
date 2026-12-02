#include "lagrange.hh"
#include "../types/data_point.hh"
#include "../basis/lagrange_basis.hh"

/* -------------------------------------------------------------------------- */

Lagrange::Lagrange(DataSet& data, double x)
    : Interpolator(data), basis(dataSet)
{
    Interval point_interval = dataSet.get_sample_interval(x);
    compute_coefficients(point_interval.leftBound, point_interval.rightBound);
}

/* -------------------------------------------------------------------------- */

void Lagrange::compute_coefficients(DataPoint leftBound, DataPoint rightBound)
{
    coefficients = {leftBound.y, rightBound.y};
}

/* -------------------------------------------------------------------------- */

DataPoint Lagrange::compute(double x)
{

    Interval point_interval = dataSet.get_sample_interval(x);
    compute_coefficients(point_interval.leftBound, point_interval.rightBound);

    std::vector<double> values = basis.evaluate_basis(x);

    double y = coefficients[0] * values[0] + coefficients[1] * values[1];

    return DataPoint{x, y};
}

/* -------------------------------------------------------------------------- */
