/// @file src/basis/tests/cubic_splines_basis_test.cc
/* -------------------------------------------------------------------------- */
#include "basis/tests/cubic_splines_basis_test.hh"

/* -------------------------------------------------------------------------- */

void CubicSplinesBasisTest::shifted_powers() {
    TestDataSet data{{2, 0}, {5, 1}};
    CubicSplinesBasis basis(data);
    TestSupport::vector_near(basis.evaluate_basis(4), {1, 2, 4, 8});
    TestSupport::vector_near(basis.evaluate_basis(2), {1, 0, 0, 0});
}

/* -------------------------------------------------------------------------- */

void CubicSplinesBasisTest::changing_intervals() {
    TestDataSet data{{0, 0}, {2, 4}, {5, 25}};
    CubicSplinesBasis basis(data);
    TestSupport::vector_near(basis.evaluate_basis(2), {1, 0, 0, 0});
    TestSupport::vector_near(basis.evaluate_basis(3), {1, 1, 1, 1});
    TestSupport::vector_near(basis.evaluate_basis(5), {1, 3, 9, 27});
}

/* -------------------------------------------------------------------------- */
