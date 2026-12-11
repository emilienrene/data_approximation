/// @file interpolator/interpolator.hh
#ifndef INTERPOLATORHEADERDEF
#define INTERPOLATORHEADERDEF

#include <iosfwd>
#include <functional>
#include "types/data_point.hh"

/** Interface for computing interpolation coefficients and evaluating an interpolant. */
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
    virtual ScalarDataPoint compute(double x) = 0;

    /// Start an ordered traversal. The fit must outlive the returned callable.
    /// @param firstX First finite sample coordinate, possibly outside the fitted domain.
    /// @return Evaluator for nondecreasing coordinates starting at firstX.
    virtual std::function<ScalarDataPoint(double)> ordered_evaluator(double firstX);
};

#endif // INTERPOLATORHEADERDEF
