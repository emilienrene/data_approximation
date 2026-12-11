/// @file interpolator/interpolator.hh
#ifndef INTERPOLATORHEADERDEF
#define INTERPOLATORHEADERDEF

#include <iosfwd>
#include <functional>
#include "types/data_point.hh"

/** Interface for computing interpolation coefficients and evaluating an interpolant. */
template<std::size_t N = 1, std::size_t M = 1>
class Interpolator
{
public:
    /* Constructors/Destructors */
    /// Destroy the fitted interpolator through its base interface.
    virtual ~Interpolator() = 0;

    /* Methods */
    //! Compute the coefficients for the full dataset.
    virtual void compute_coefficients() = 0;
    /**
     * Write CSV rows describing the fitted coefficients in this method's basis.
     *
     * @param[out] output Destination for the CSV header and coefficient records.
     */
    virtual void write_coefficients(std::ostream &output) const = 0;
    /**
     * Evaluate the interpolant at x.
     *
     * @param x Finite query coordinate; outside the knots, evaluate the polynomial extension.
     * @return The query coordinate paired with its interpolated or extrapolated ordinate.
     */
    virtual DataPoint<N, M> compute(typename DataPoint<N, M>::Input x) = 0;

    /// Start an ordered traversal. The fit must outlive the returned callable.
    /// @param firstX First finite sample coordinate, possibly outside the fitted domain.
    /// @return Evaluator for nondecreasing coordinates starting at firstX.
    virtual std::function<DataPoint<N, M>(typename DataPoint<N, M>::Input)> ordered_evaluator(typename DataPoint<N, M>::Input firstX);
};

#include "interpolator/interpolator.cc"

#endif // INTERPOLATORHEADERDEF
