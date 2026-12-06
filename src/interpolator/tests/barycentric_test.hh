#ifndef BARYCENTRICTESTHEADERDEF
#define BARYCENTRICTESTHEADERDEF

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
      RAMDataSet data({{-1, 2}, {0, 1}, {2, 5}, {4, 57}});
      Barycentric interpolation(data);
      for (double x : {-1.0, -0.5, 0.0, 0.5, 2.0, 3.0, 4.0}) {
          DataPoint value = interpolation.compute(x);
          TestSupport::near(value.x, x);
          TestSupport::near(value.y, x*x*x - 2*x + 1);
      }
  }

  //! Refit all nodes, including both endpoints.
  static void full_dataset()
  {
      RAMDataSet data({{-1, 100}, {0, 0}, {1, 1}, {3, 9}, {4, 200}});
      Barycentric interpolation(data);
      interpolation.compute_coefficients();
      for (std::size_t i = 0; i < data.size(); ++i) {
          auto point = data.get_point(i);
          TestSupport::near(interpolation.compute(point.x).y, point.y);
      }
  }

  //! Preserve a constant for repeated queries.
  static void constant_reproduction()
  {
      RAMDataSet data({{0, 7}, {1, 7}, {4, 7}});
      Barycentric interpolation(data);
      for (double x : {3.0, 0.0, 0.25, 4.0, 1.0}) {
          TestSupport::near(interpolation.compute(x).y, 7);
      }
  }
};

/* -------------------------------------------------------------------------- */
#endif //BARYCENTRICTESTHEADERDEF
