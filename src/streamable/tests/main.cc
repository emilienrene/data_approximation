#include "streamable/tests/spline_coefficients_test.hh"
#include "tests/test_support.hh"

int main(int argc, char* argv[])
{
    return TestSupport::run(argc, argv, {
        {"SplineCoefficientsTest.run", SplineCoefficientsTest::run}
    });
}
