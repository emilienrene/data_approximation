#include "lagrange_basis.hh"

/* -------------------------------------------------------------------------- */

std::vector<double> LagrangeBasis::evaluate_basis(double x)
{
    Interval point_interval = dataSet.get_sample_interval(x);
    double x_0 = point_interval.leftBound;
    double x_1 = point_interval.rightBound;
    
    double L_0 = (x_1 - x) / (x_1 - x_0);
    double L_1 = (x - x_0) / (x_1 - x_0);

    std::vector<double> basis = {L_0, L_1}; 

    return basis;
}

/* --------------------------------------------------------------------------- */
