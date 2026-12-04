#ifndef __BARYCENTRICBASISTEST__HH__
#define __BARYCENTRICBASISTEST__HH__

/* -------------------------------------------------------------------------- */
#include "../../tests/test_dataset.hh"
#include "../../tests/test_support.hh"
#include "../barycentric_basis.hh"

/**
 * Tests specific to BarycentricBasis, using valid dataset fixtures.
 */

class BarycentricBasisTest
{

  /* ------------------------------------------------------------------------ */
  /* Methods                                                                  */
  /* ------------------------------------------------------------------------ */

public:
  //! Return one basis entry per node with exact node selection.
  static void cardinal_nodes()
  {
      TestDataSet data{{0, 0}, {1, 1}, {3, 9}};
      BarycentricBasis basis(data, data.get_point(0), data.get_point(2));
      TestSupport::vector_near(basis.evaluate_basis(0), {1, 0, 0});
      TestSupport::vector_near(basis.evaluate_basis(1), {0, 1, 0});
      TestSupport::vector_near(basis.evaluate_basis(3), {0, 0, 1});
  }

  //! Compare against independently evaluated Lagrange cardinal polynomials.
  static void nonuniform_weights()
  {
      TestDataSet data{{0, 0}, {1, 1}, {3, 9}};
      BarycentricBasis basis(data, data.get_point(0), data.get_point(2));
      TestSupport::vector_near(basis.evaluate_basis(2), {-1.0 / 3, 1, 1.0 / 3});
      TestSupport::vector_near(basis.evaluate_basis(0.5), {5.0 / 12, 5.0 / 8, -1.0 / 24});
  }

  //! Use only the nodes inside the requested sample bounds.
  static void selected_bounds()
  {
      TestDataSet data{{-2, 4}, {0, 0}, {1, 1}, {3, 9}, {5, 25}};
      BarycentricBasis basis(data, data.get_point(1), data.get_point(3));
      TestSupport::vector_near(basis.evaluate_basis(2), {-1.0 / 3, 1, 1.0 / 3});
  }

  //! Reduce to linear basis values for two samples.
  static void two_nodes()
  {
      TestDataSet data{{2, 4}, {6, 8}};
      BarycentricBasis basis(data, data.get_point(0), data.get_point(1));
      TestSupport::vector_near(basis.evaluate_basis(3), {0.75, 0.25});
  }
};

/* -------------------------------------------------------------------------- */
#endif //__BARYCENTRICBASISTEST__HH__
