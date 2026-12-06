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
  static void endpoints()
  {
      TestDataSet data{{2, 5}, {6, 9}};
      LagrangeBasis basis(data);
      TestSupport::vector_near(basis.evaluate_basis(2), {1, 0});
      TestSupport::vector_near(basis.evaluate_basis(6), {0, 1});
  }

  //! Use actual interval spacing and preserve partition of unity.
  static void interior_weights()
  {
      TestDataSet data{{2, 5}, {6, 9}};
      LagrangeBasis basis(data);
      TestSupport::vector_near(basis.evaluate_basis(3), {0.75, 0.25});
      TestSupport::vector_near(basis.evaluate_basis(4), {0.5, 0.5});
  }

  //! Reuse the same basis across nonuniform intervals.
  static void changing_intervals()
  {
      TestDataSet data{{0, 0}, {1, 1}, {4, 16}};
      LagrangeBasis basis(data);
      TestSupport::vector_near(basis.evaluate_basis(2), {-0.5, 4.0 / 3, 1.0 / 6});
      TestSupport::vector_near(basis.evaluate_basis(0.25), {45.0 / 64, 5.0 / 16, -1.0 / 64});
      TestSupport::vector_near(basis.evaluate_basis(1), {0, 1, 0});
  }
};

/* -------------------------------------------------------------------------- */
#endif //LAGRANGEBASISTESTHEADERDEF
