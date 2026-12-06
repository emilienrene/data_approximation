#ifndef INTERPOLATORHEADERDEF
#define INTERPOLATORHEADERDEF

#include <iosfwd>
#include "../types/data_point.hh"

/** Interface for computing interpolation coefficients and evaluating an interpolant. */
class Interpolator {
public:
    /* Constructors/Destructors */
    virtual ~Interpolator() = 0;

    /* Methods */
    //! Compute the coefficients for the full dataset.
    virtual void compute_coefficients() = 0;
    //! Write CSV rows describing the fitted coefficients in this method's basis.
    virtual void write_coefficients(std::ostream& output) const = 0;
    //! Evaluate the interpolant at x.
    virtual DataPoint compute(double x) = 0;
};

#endif // INTERPOLATORHEADERDEF
