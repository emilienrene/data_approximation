/// @file interpolator/tests/barycentric_test.hh
#ifndef BARYCENTRICTESTHEADERDEF
#define BARYCENTRICTESTHEADERDEF

/* -------------------------------------------------------------------------- */
#include "tests/test_dataset.hh"
#include "tests/test_support.hh"
#include "interpolator/barycentric.hh"

/**
 * Tests specific to Barycentric, using valid dataset fixtures.
 */

class BarycentricTest
{

  /* ------------------------------------------------------------------------ */
  /* Methods                                                                  */
  /* ------------------------------------------------------------------------ */

public:
  //! Reproduce a cubic using four nonuniform samples.
  static void polynomial_reproduction();

  //! Refit all nodes, including both endpoints.
  static void full_dataset();

  //! Preserve a constant for repeated queries.
  static void constant_reproduction();
  /// Check RAM-only construction and numerical edge cases.
  static void ram_cases();

};

/* -------------------------------------------------------------------------- */
#endif //BARYCENTRICTESTHEADERDEF
