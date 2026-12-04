#ifndef __BARYCENTRICTEST__HH__
#define __BARYCENTRICTEST__HH__

/* -------------------------------------------------------------------------- */
#include "../../tests/test_dataset.hh"
#include "../../tests/test_support.hh"
#include "../barycentric.hh"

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
  static void polynomial_reproduction()
  {
      TestDataSet data{{-1, 2}, {0, 1}, {2, 5}, {4, 57}};
      Barycentric interpolation(data, data.get_point(0), data.get_point(3));
      for (double x : {-1.0, -0.5, 0.0, 0.5, 2.0, 3.0, 4.0}) {
          DataPoint value = interpolation.compute(x);
          TestSupport::near(value.x, x);
          TestSupport::near(value.y, x*x*x - 2*x + 1);
      }
  }

  //! Exclude valid samples outside the interpolation range.
  static void selected_bounds()
  {
      TestDataSet data{{-1, 100}, {0, 0}, {1, 1}, {3, 9}, {4, 200}};
      Barycentric interpolation(data, data.get_point(1), data.get_point(3));
      TestSupport::near(interpolation.compute(2).y, 4);
      TestSupport::near(interpolation.compute(0.5).y, 0.25);
  }

  //! Preserve a constant for repeated queries.
  static void constant_reproduction()
  {
      TestDataSet data{{0, 7}, {1, 7}, {4, 7}};
      Barycentric interpolation(data, data.get_point(0), data.get_point(2));
      for (double x : {3.0, 0.0, 0.25, 4.0, 1.0}) {
          TestSupport::near(interpolation.compute(x).y, 7);
      }
  }
};

/* -------------------------------------------------------------------------- */
#endif //__BARYCENTRICTEST__HH__
