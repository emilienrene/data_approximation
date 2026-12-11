/// @file src/interpolator/tests/main.cpp
/* -------------------------------------------------------------------------- */
#include "interpolator/tests/interpolator_test.hh"
#include "interpolator/tests/lagrange_test.hh"
#include "interpolator/tests/barycentric_test.hh"
#include "interpolator/tests/cubic_splines_test.hh"
#include "interpolator/tests/natural_splines_test.hh"
//! Master test entry point for the interpolator module.

/* -------------------------------------------------------------------------- */

int main(int argc, char* argv[])
{
    return TestSupport::run(argc, argv, {
        {"InterpolatorTest.reference_and_dispatch", InterpolatorTest::reference_and_dispatch},
        {"InterpolatorTest.virtual_destruction", InterpolatorTest::virtual_destruction},
        {"LagrangeTest.linear_reproduction", LagrangeTest::linear_reproduction},
        {"LagrangeTest.changing_coefficients", LagrangeTest::changing_coefficients},
        {"BarycentricTest.polynomial_reproduction", BarycentricTest::polynomial_reproduction},
        {"BarycentricTest.full_dataset", BarycentricTest::full_dataset},
        {"BarycentricTest.constant_reproduction", BarycentricTest::constant_reproduction},
        {"CubicSplinesTest.boundary_dispatch_and_quadratic", CubicSplinesTest::boundary_dispatch_and_quadratic},
        {"CubicSplinesTest.nonzero_interval_origin", CubicSplinesTest::nonzero_interval_origin},
        {"NaturalSplinesTest.full_dataset", NaturalSplinesTest::full_dataset},
        {"NaturalSplinesTest.query_bounds", NaturalSplinesTest::query_bounds},
        {"NaturalSplinesTest.insufficient_samples", NaturalSplinesTest::insufficient_samples},
        {"NaturalSplinesTest.known_curve", NaturalSplinesTest::known_curve},
        {"NaturalSplinesTest.two_point_line", NaturalSplinesTest::two_point_line},
        {"NaturalSplinesTest.nonuniform_affine", NaturalSplinesTest::nonuniform_affine},
        {"NaturalSplinesTest.smoothness_and_natural_ends", NaturalSplinesTest::smoothness_and_natural_ends}
    });
}

/* -------------------------------------------------------------------------- */
