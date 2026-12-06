#ifndef LAGRANGETESTHEADERDEF
#define LAGRANGETESTHEADERDEF

/* -------------------------------------------------------------------------- */
#include "../../tests/test_dataset.hh"
#include "../../tests/test_support.hh"
#include "../lagrange.hh"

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
  static void linear_reproduction()
  {
      RAMDataSet data({{0, 1}, {2, 5}, {5, 11}});
      Lagrange interpolation(data);
      for (double x : {0.0, 0.5, 2.0, 3.5, 5.0}) {
          DataPoint value = interpolation.compute(x);
          TestSupport::near(value.x, x);
          TestSupport::near(value.y, 2 * x + 1);
      }
  }

  //! Reproduce the quadratic 3x - x^2 across both nonuniform intervals.
  static void changing_coefficients()
  {
      RAMDataSet data({{0, 0}, {1, 2}, {3, 0}});
      Lagrange interpolation(data);
      TestSupport::near(interpolation.compute(0.5).y, 1.25);
      TestSupport::near(interpolation.compute(2).y, 2);
      TestSupport::near(interpolation.compute(0.25).y, 0.6875);
      TestSupport::near(interpolation.compute(1).y, 2);
  }
};

/* -------------------------------------------------------------------------- */
#endif //LAGRANGETESTHEADERDEF
