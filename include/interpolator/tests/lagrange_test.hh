/// @file interpolator/tests/lagrange_test.hh
#ifndef LAGRANGETESTHEADERDEF
#define LAGRANGETESTHEADERDEF

/* -------------------------------------------------------------------------- */
#include "tests/test_dataset.hh"
#include "tests/test_support.hh"
#include "interpolator/lagrange.hh"

/**
 * Tests specific to Lagrange, using valid dataset fixtures.
 */

class LagrangeTest
{

  /* ------------------------------------------------------------------------ */
  /* Methods                                                                  */
  /* ------------------------------------------------------------------------ */

public:
  //! Reproduce an affine function on nonuniform intervals.
  static void linear_reproduction();

  //! Reproduce the quadratic 3x - x^2 across both nonuniform intervals.
  static void changing_coefficients();
  /// Check RAM-only construction and numerical edge cases.
  static void ram_cases();

};

/* -------------------------------------------------------------------------- */
#endif //LAGRANGETESTHEADERDEF
