#include "interpolator/tests/interpolator_test.hh"
#include "interpolator/tests/lagrange_test.hh"
#include "interpolator/tests/barycentric_test.hh"
#include "interpolator/tests/cubic_splines_test.hh"

int main(int argc, char* argv[])
{
    return TestSupport::run(argc, argv, {
        {"LagrangeTest.ram_cases", LagrangeTest::ram_cases},
        {"BarycentricTest.ram_cases", BarycentricTest::ram_cases},
        {"CubicSplinesTest.streaming", CubicSplinesTest::streaming},
        {"InterpolatorTest.reference_and_dispatch", InterpolatorTest::reference_and_dispatch},
        {"InterpolatorTest.virtual_destruction", InterpolatorTest::virtual_destruction},
        {"LagrangeTest.linear_reproduction", LagrangeTest::linear_reproduction},
        {"LagrangeTest.changing_coefficients", LagrangeTest::changing_coefficients},
        {"BarycentricTest.polynomial_reproduction", BarycentricTest::polynomial_reproduction},
        {"BarycentricTest.full_dataset", BarycentricTest::full_dataset},
        {"BarycentricTest.constant_reproduction", BarycentricTest::constant_reproduction},
        {"CubicSplinesTest.boundary_dispatch_and_quadratic", CubicSplinesTest::boundary_dispatch_and_quadratic},
        {"CubicSplinesTest.nonzero_interval_origin", CubicSplinesTest::nonzero_interval_origin},
        {"CubicSplinesTest.full_dataset", CubicSplinesTest::full_dataset},
        {"CubicSplinesTest.query_bounds", CubicSplinesTest::query_bounds},
        {"CubicSplinesTest.insufficient_samples", CubicSplinesTest::insufficient_samples},
        {"CubicSplinesTest.known_curve", CubicSplinesTest::known_curve},
        {"CubicSplinesTest.two_point_line", CubicSplinesTest::two_point_line},
        {"CubicSplinesTest.nonuniform_affine", CubicSplinesTest::nonuniform_affine},
        {"CubicSplinesTest.smoothness_and_natural_ends", CubicSplinesTest::smoothness_and_natural_ends}
    });
}
