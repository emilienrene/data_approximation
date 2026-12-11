/// @file src/basis/tests/main.cpp
/* -------------------------------------------------------------------------- */
#include "basis/tests/basis_test.hh"
#include "basis/tests/lagrange_basis_test.hh"
#include "basis/tests/barycentric_basis_test.hh"
#include "basis/tests/cubic_splines_basis_test.hh"
//! Master test entry point for the basis module.

/* -------------------------------------------------------------------------- */

int main(int argc, char* argv[])
{
    return TestSupport::run(argc, argv, {
        {"BasisTest.reference_and_dispatch", BasisTest::reference_and_dispatch},
        {"BasisTest.virtual_destruction", BasisTest::virtual_destruction},
        {"LagrangeBasisTest.endpoints", LagrangeBasisTest::endpoints},
        {"LagrangeBasisTest.interior_weights", LagrangeBasisTest::interior_weights},
        {"LagrangeBasisTest.changing_intervals", LagrangeBasisTest::changing_intervals},
        {"BarycentricBasisTest.cardinal_nodes", BarycentricBasisTest::cardinal_nodes},
        {"BarycentricBasisTest.nonuniform_weights", BarycentricBasisTest::nonuniform_weights},
        {"BarycentricBasisTest.full_dataset", BarycentricBasisTest::full_dataset},
        {"BarycentricBasisTest.two_nodes", BarycentricBasisTest::two_nodes},
        {"CubicSplinesBasisTest.shifted_powers", CubicSplinesBasisTest::shifted_powers},
        {"CubicSplinesBasisTest.changing_intervals", CubicSplinesBasisTest::changing_intervals}
    });
}

/* -------------------------------------------------------------------------- */
