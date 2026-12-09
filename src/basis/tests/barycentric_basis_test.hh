/// @file src/basis/tests/barycentric_basis_test.hh
#ifndef BARYCENTRICBASISTESTHEADERDEF
#define BARYCENTRICBASISTESTHEADERDEF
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
  static void cardinal_nodes();

  //! Compare against independently evaluated Lagrange cardinal polynomials.
  static void nonuniform_weights();

  //! Include both outer nodes in the cardinal basis.
  static void full_dataset();

  //! Reduce to linear basis values for two samples.
  static void two_nodes();
};
/* -------------------------------------------------------------------------- */
#endif //BARYCENTRICBASISTESTHEADERDEF
