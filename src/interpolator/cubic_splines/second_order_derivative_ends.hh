#ifndef SECONDORDERDERIVATIVEENDSHEADERDEF
#define SECONDORDERDERIVATIVEENDSHEADERDEF
#include "cubic_splines.hh"

/// Prescribe the second derivative at both outer knots. Zero gives a natural spline.
class SecondOrderDerivativeEnds : public CubicSplines {
public:
    /// Fit with the same specified curvature at both endpoints.
    explicit SecondOrderDerivativeEnds(DataSet& data,
                              std::size_t chunkIntervals = 4096, double secondDerivative = 0.0)
        : CubicSplines(data, {Derivative::second, secondDerivative}, chunkIntervals) {}
};

#endif // SECONDORDERDERIVATIVEENDSHEADERDEF
