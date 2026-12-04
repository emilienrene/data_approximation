#ifndef __LAGRANGETEST__HH__
#define __LAGRANGETEST__HH__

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
      TestDataSet data{{0, 1}, {2, 5}, {5, 11}};
      Lagrange interpolation(data, 0.5);
      for (double x : {0.0, 0.5, 2.0, 3.5, 5.0}) {
          DataPoint value = interpolation.compute(x);
          TestSupport::near(value.x, x);
          TestSupport::near(value.y, 2 * x + 1);
      }
  }

  //! Refresh neighboring y-values when queries change intervals.
  static void changing_coefficients()
  {
      TestDataSet data{{0, 0}, {1, 2}, {3, 0}};
      Lagrange interpolation(data, 0.5);
      TestSupport::near(interpolation.compute(0.5).y, 1);
      TestSupport::near(interpolation.compute(2).y, 1);
      TestSupport::near(interpolation.compute(0.25).y, 0.5);
      TestSupport::near(interpolation.compute(1).y, 2);
  }
};

/* -------------------------------------------------------------------------- */
#endif //__LAGRANGETEST__HH__
