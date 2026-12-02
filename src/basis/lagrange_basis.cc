#include "lagrange_basis.hh"
#include <stdexcept>

/* -------------------------------------------------------------------------- */

std::vector<double> LagrangeBasis::evaluate_basis(double x)
{
    Interval point_interval = dataSet.get_sample_interval(x);
    double x_0 = point_interval.leftBound.x;
    double x_1 = point_interval.rightBound.x;

    if (x_1 == x_0) {
        throw std::invalid_argument("Sample x-coordinates must be different.");
    }
    
    double L_0 = (x_1 - x) / (x_1 - x_0);
    double L_1 = (x - x_0) / (x_1 - x_0);

    std::vector<double> basis = {L_0, L_1}; 

    return basis;
}

/* --------------------------------------------------------------------------- */
