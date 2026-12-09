/// @file src/basis/tests/lagrange_basis_test.hh
#ifndef LAGRANGEBASISTESTHEADERDEF
#define LAGRANGEBASISTESTHEADERDEF
/* -------------------------------------------------------------------------- */
#include "../../tests/test_dataset.hh"
#include "../../tests/test_support.hh"
#include "../lagrange_basis.hh"

/**
 * Tests specific to LagrangeBasis, using valid dataset fixtures.
 */

class LagrangeBasisTest
{

    /* ------------------------------------------------------------------------ */
    /* Methods                                                                  */
    /* ------------------------------------------------------------------------ */

public:
  //! Return cardinal values at both sample endpoints.
  static void endpoints();

  //! Use actual interval spacing and preserve partition of unity.
  static void interior_weights();

  //! Reuse the same basis across nonuniform intervals.
  static void changing_intervals();
};
/* -------------------------------------------------------------------------- */
#endif //LAGRANGEBASISTESTHEADERDEF
