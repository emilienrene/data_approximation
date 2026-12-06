#include "second_order_derivative_ends.hh"

SecondOrderDerivativeEnds::SecondOrderDerivativeEnds(DataSet& data, std::size_t chunkIntervals, double secondDerivative)
    : CubicSplines(data, {Derivative::second, secondDerivative}, chunkIntervals) {}
