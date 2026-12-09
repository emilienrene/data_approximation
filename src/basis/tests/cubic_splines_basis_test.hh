/// @file src/basis/tests/cubic_splines_basis_test.hh
#ifndef CUBICSPLINESBASISTESTHEADERDEF
#define CUBICSPLINESBASISTESTHEADERDEF
/* -------------------------------------------------------------------------- */
#include "../../tests/test_dataset.hh"
#include "../../tests/test_support.hh"
#include "../cubic_splines_basis.hh"

/**
 * Tests specific to CubicSplinesBasis, using valid dataset fixtures.
 */

class CubicSplinesBasisTest
{

    /* ------------------------------------------------------------------------ */
    /* Methods                                                                  */
    /* ------------------------------------------------------------------------ */

public:
  //! Evaluate powers relative to the interval origin rather than global x.
  static void shifted_powers();

  //! Use the new origin after an interior knot and handle the final sample.
  static void changing_intervals();
};
/* -------------------------------------------------------------------------- */
#endif //CUBICSPLINESBASISTESTHEADERDEF
