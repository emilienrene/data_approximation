/// @file src/interpolator/tests/lagrange_test.cc
/* -------------------------------------------------------------------------- */
#include "interpolator/tests/lagrange_test.hh"

/* -------------------------------------------------------------------------- */

void LagrangeTest::linear_reproduction() {
    RAMDataSet data({{0, 1}, {2, 5}, {5, 11}});
    Lagrange interpolation(data);
    for (double x : {0.0, 0.5, 2.0, 3.5, 5.0}) {
        DataPoint value = interpolation.compute(x);
        TestSupport::near(value.x(), x);
        TestSupport::near(value.y(), 2 * x + 1);
    }
}

/* -------------------------------------------------------------------------- */

void LagrangeTest::changing_coefficients() {
    RAMDataSet data({{0, 0}, {1, 2}, {3, 0}});
    Lagrange interpolation(data);
    TestSupport::near(interpolation.compute(0.5).y(), 1.25);
    TestSupport::near(interpolation.compute(2).y(), 2);
    TestSupport::near(interpolation.compute(0.25).y(), 0.6875);
    TestSupport::near(interpolation.compute(1).y(), 2);
}

/* -------------------------------------------------------------------------- */
