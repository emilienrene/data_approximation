/// @file src/basis/tests/lagrange_basis_test.cc
/* -------------------------------------------------------------------------- */
#include "basis/tests/lagrange_basis_test.hh"

/* -------------------------------------------------------------------------- */

void LagrangeBasisTest::endpoints() {
    TestDataSet data{{2, 5}, {6, 9}};
    LagrangeBasis basis(data);
    TestSupport::vector_near(basis.evaluate_basis(2), {1, 0});
    TestSupport::vector_near(basis.evaluate_basis(6), {0, 1});
}

/* -------------------------------------------------------------------------- */

void LagrangeBasisTest::interior_weights() {
    TestDataSet data{{2, 5}, {6, 9}};
    LagrangeBasis basis(data);
    TestSupport::vector_near(basis.evaluate_basis(3), {0.75, 0.25});
    TestSupport::vector_near(basis.evaluate_basis(4), {0.5, 0.5});
}

/* -------------------------------------------------------------------------- */

void LagrangeBasisTest::changing_intervals() {
    TestDataSet data{{0, 0}, {1, 1}, {4, 16}};
    LagrangeBasis basis(data);
    TestSupport::vector_near(basis.evaluate_basis(2), {-0.5, 4.0 / 3, 1.0 / 6});
    TestSupport::vector_near(basis.evaluate_basis(0.25), {45.0 / 64, 5.0 / 16, -1.0 / 64});
    TestSupport::vector_near(basis.evaluate_basis(1), {0, 1, 0});
}

/* -------------------------------------------------------------------------- */
