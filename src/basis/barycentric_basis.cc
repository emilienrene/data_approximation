#include "barycentric_basis.hh"
#include <iostream>
#include <vector>

/* -------------------------------------------------------------------------- */

std::vector<double> BarycentricBasis::evaluate_basis(double x)
{
    std::vector<double> nodes;
    nodes.push_back(leftBound);

    double current = leftBound;

    while (current < rightBound) {
        Interval interval = dataSet.get_sample_interval(current);
        double next = interval.rightBound;

        if (next > rightBound) {
            std::cout << "Right bound is not a sample; stopping at previous point.\n";
            break;
        }

        nodes.push_back(next);
        current = next;
    }
}

/* --------------------------------------------------------------------------- */
