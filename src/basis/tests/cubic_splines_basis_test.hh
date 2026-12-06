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
  static void shifted_powers()
  {
      TestDataSet data{{2, 0}, {5, 1}};
      CubicSplinesBasis basis(data);
      TestSupport::vector_near(basis.evaluate_basis(4), {1, 2, 4, 8});
      TestSupport::vector_near(basis.evaluate_basis(2), {1, 0, 0, 0});
  }

  //! Use the new origin after an interior knot and handle the final sample.
  static void changing_intervals()
  {
      TestDataSet data{{0, 0}, {2, 4}, {5, 25}};
      CubicSplinesBasis basis(data);
      TestSupport::vector_near(basis.evaluate_basis(2), {1, 0, 0, 0});
      TestSupport::vector_near(basis.evaluate_basis(3), {1, 1, 1, 1});
      TestSupport::vector_near(basis.evaluate_basis(5), {1, 3, 9, 27});
  }
};

/* -------------------------------------------------------------------------- */
#endif //CUBICSPLINESBASISTESTHEADERDEF
