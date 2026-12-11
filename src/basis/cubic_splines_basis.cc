/// @file src/basis/cubic_splines_basis.cc
/* -------------------------------------------------------------------------- */
#include "basis/cubic_splines_basis.hh"

/* -------------------------------------------------------------------------- */

std::vector<double> CubicSplinesBasis::evaluate_basis(double x)
{
    Interval point_interval = dataSet.get_sample_interval(x);
    double x_0 = point_interval.leftBound().x();

    double t = (x - x_0);

    std::vector<double> basis = {1.0, t, t*t, t*t*t}; 

    return basis;
}

/* -------------------------------------------------------------------------- */
