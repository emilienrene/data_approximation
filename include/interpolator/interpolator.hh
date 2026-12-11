/// @file include/interpolator/interpolator.hh
#ifndef INTERPOLATORHEADERDEF
#define INTERPOLATORHEADERDEF

/* -------------------------------------------------------------------------- */
#include <iosfwd>
#include "types/data_point.hh"

/**
 * Interface for computing interpolation coefficients and evaluating an interpolant.
 */
class Interpolator
{

    /* ------------------------------------------------------------------------ */
    /* Methods                                                                  */
    /* ------------------------------------------------------------------------ */

public:
    /// Destroy the fitted interpolator through its base interface.
    virtual ~Interpolator() = 0;
    //! Compute the coefficients for the full dataset.
    virtual void compute_coefficients() = 0;
    //! Write CSV rows describing the fitted coefficients in this method's basis.
    /// @param[out] output Destination for the CSV header and coefficient records.
    virtual void write_coefficients(std::ostream &output) const = 0;
    //! Evaluate the interpolant at x.
    /// @param x Query coordinate within the fitted knot range.
    /// @return The query coordinate paired with its interpolated ordinate.
    virtual DataPoint compute(double x) = 0;
};

/* -------------------------------------------------------------------------- */
#endif // INTERPOLATORHEADERDEF
