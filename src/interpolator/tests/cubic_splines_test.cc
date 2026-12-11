/// @file src/interpolator/tests/cubic_splines_test.cc
/* -------------------------------------------------------------------------- */
#include "interpolator/tests/cubic_splines_test.hh"

/* -------------------------------------------------------------------------- */

void CubicSplinesTest::boundary_dispatch_and_quadratic() {
    TestDataSet data{{0, 0}, {1, 1}, {3, 9}, {4, 16}};
    CubicSplines spline(data, {CubicSplines::prescribed_curvature(2),
                               CubicSplines::prescribed_curvature(2)});
    for (double x : {0.0, 0.5, 1.0, 2.0, 3.0, 3.5, 4.0}) {
        DataPoint value = spline.compute(x);
        TestSupport::near(value.x(), x);
        TestSupport::near(value.y(), x*x);
    }
}

/* -------------------------------------------------------------------------- */

void CubicSplinesTest::nonzero_interval_origin() {
    TestDataSet data{{2, 4}, {3, 9}, {6, 36}};
    CubicSplines spline(data, {CubicSplines::prescribed_curvature(2),
                               CubicSplines::prescribed_curvature(2)});
    TestSupport::near(spline.compute(5).y(), 25);
    TestSupport::near(spline.compute(2.5).y(), 6.25);
    TestSupport::near(spline.compute(6).y(), 36);
}

/* -------------------------------------------------------------------------- */
