/// @file src/basis/tests/barycentric_basis_test.cc
/* -------------------------------------------------------------------------- */
#include "basis/tests/barycentric_basis_test.hh"

/* -------------------------------------------------------------------------- */

void BarycentricBasisTest::cardinal_nodes() {
    TestDataSet data{{0, 0}, {1, 1}, {3, 9}};
    BarycentricBasis basis(data);
    TestSupport::vector_near(basis.evaluate_basis(0), {1, 0, 0});
    TestSupport::vector_near(basis.evaluate_basis(1), {0, 1, 0});
    TestSupport::vector_near(basis.evaluate_basis(3), {0, 0, 1});
    TestSupport::throws<std::out_of_range>([&] { basis.evaluate_basis(4); });
}

/* -------------------------------------------------------------------------- */

void BarycentricBasisTest::nonuniform_weights() {
    TestDataSet data{{0, 0}, {1, 1}, {3, 9}};
    BarycentricBasis basis(data);
    TestSupport::vector_near(basis.evaluate_basis(2), {-1.0 / 3, 1, 1.0 / 3});
    TestSupport::vector_near(basis.evaluate_basis(0.5), {5.0 / 12, 5.0 / 8, -1.0 / 24});
}

/* -------------------------------------------------------------------------- */

void BarycentricBasisTest::full_dataset() {
    TestDataSet data{{-2, 4}, {0, 0}, {1, 1}, {3, 9}, {5, 25}};
    BarycentricBasis basis(data);
    TestSupport::vector_near(basis.evaluate_basis(5), {0, 0, 0, 0, 1});
}

/* -------------------------------------------------------------------------- */

void BarycentricBasisTest::two_nodes() {
    TestDataSet data{{2, 4}, {6, 8}};
    BarycentricBasis basis(data);
    TestSupport::vector_near(basis.evaluate_basis(3), {0.75, 0.25});
}

/* -------------------------------------------------------------------------- */
