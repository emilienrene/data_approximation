#ifndef CUBICSPLINESTESTHEADERDEF
#define CUBICSPLINESTESTHEADERDEF

/* -------------------------------------------------------------------------- */
#include "../../tests/test_dataset.hh"
#include "../../tests/test_support.hh"
#include "../cubic_splines/second_order_derivative_ends.hh"
#include <type_traits>

/**
 * Tests specific to CubicSplines, using valid dataset fixtures.
 */

class CubicSplinesTest
{

  /* ------------------------------------------------------------------------ */
  /* Methods                                                                  */
  /* ------------------------------------------------------------------------ */

public:
  //! Solve the shared system with nonzero second-derivative boundary conditions.
  static void boundary_dispatch_and_quadratic();

  //! Select the coefficient map entry matching the queried interval.
  static void nonzero_interval_origin();
};

/* -------------------------------------------------------------------------- */
#endif //CUBICSPLINESTESTHEADERDEF
