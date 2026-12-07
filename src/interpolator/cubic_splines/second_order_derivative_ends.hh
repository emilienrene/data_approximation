#ifndef SECONDORDERDERIVATIVEENDSHEADERDEF
#define SECONDORDERDERIVATIVEENDSHEADERDEF
#include "cubic_splines.hh"

/// Prescribe the second derivative at both outer knots. Zero gives a natural spline.
class SecondOrderDerivativeEnds : public CubicSplines {
public:
    /// Fit with the same specified curvature at both endpoints.
    /// @param data Borrowed knots in increasing x order. The dataset must outlive the fit.
    /// @param chunkIntervals Positive maximum number of intervals per disk-solver block.
    /// @param secondDerivative Curvature imposed at both endpoints. Zero gives the natural spline.
    explicit SecondOrderDerivativeEnds(DataSet& data,
                              std::size_t chunkIntervals = 4096, double secondDerivative = 0.0);
};

#endif // SECONDORDERDERIVATIVEENDSHEADERDEF
