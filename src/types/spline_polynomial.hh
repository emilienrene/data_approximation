#ifndef SPLINEPOLYNOMIALHEADERDEF
#define SPLINEPOLYNOMIALHEADERDEF

#include "record.hh"

//! Coefficients of 1, (x - x_i), (x - x_i)^2, (x - x_i)^3.
struct SplinePolynomial : Record<4> {};

#endif // SPLINEPOLYNOMIALHEADERDEF
