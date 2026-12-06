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
  static void boundary_dispatch_and_quadratic()
  {
      TestDataSet data{{0, 0}, {1, 1}, {3, 9}, {4, 16}};
      SecondOrderDerivativeEnds spline(data, 4096, 2.0);
      for (double x : {0.0, 0.5, 1.0, 2.0, 3.0, 3.5, 4.0}) {
          DataPoint value = spline.compute(x);
          TestSupport::near(value.x, x);
          TestSupport::near(value.y, x*x);
      }
  }

  //! Select the coefficient map entry matching the queried interval.
  static void nonzero_interval_origin()
  {
      TestDataSet data{{2, 4}, {3, 9}, {6, 36}};
      SecondOrderDerivativeEnds spline(data, 4096, 2.0);
      TestSupport::near(spline.compute(5).y, 25);
      TestSupport::near(spline.compute(2.5).y, 6.25);
      TestSupport::near(spline.compute(6).y, 36);
  }
};

/* -------------------------------------------------------------------------- */
#endif //CUBICSPLINESTESTHEADERDEF
