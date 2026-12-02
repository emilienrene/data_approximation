#include "natural_splines.hh"

/* -------------------------------------------------------------------------- */

NaturalSplines::NaturalSplines(DataSet& data, DataPoint left, DataPoint right)
    : CubicSplines(data, left, right)
{
    compute_coefficients(left, right);
}

/* -------------------------------------------------------------------------- */

void NaturalSplines::apply_boundary_conditions(
    std::vector<double>& lower,
    std::vector<double>& diagonal,
    std::vector<double>& upper,
    std::vector<double>& rhs)
{
    diagonal.front() = 1.0;
    diagonal.back() = 1.0;
    upper.front() = 0.0;
    lower.back() = 0.0;
    rhs.front() = 0.0;
    rhs.back() = 0.0;
}

/* -------------------------------------------------------------------------- */
