/// @file types/spline_polynomial.hh
#ifndef SPLINEPOLYNOMIALHEADERDEF
#define SPLINEPOLYNOMIALHEADERDEF

#include "types/record.hh"

//! Coefficients of 1, (x - x_i), (x - x_i)^2, (x - x_i)^3.
struct SplinePolynomial : Record<4> {
    /// Construct and validate the numeric fields in file order.
    explicit SplinePolynomial(const Fields& fields) : Record<4>(fields) { validate(); }

    /// Construct a zero-filled record.
    SplinePolynomial() : SplinePolynomial(Fields{}) {}
};

#endif // SPLINEPOLYNOMIALHEADERDEF
