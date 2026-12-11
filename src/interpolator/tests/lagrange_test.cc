#include "interpolator/tests/lagrange_test.hh"
#include "data_set/disk_data_set.hh"
#include "data_set/r_a_m_data_set.hh"
#include "interpolator/lagrange.hh"
#include "tests/test_support.hh"
#include <type_traits>

void LagrangeTest::linear_reproduction() {
    RAMDataSet<> data({{0, 1}, {2, 5}, {5, 11}});
    Lagrange interpolation(data);
    for (double x : {-2.0, 0.0, 0.5, 2.0, 3.5, 5.0, 7.0}) {
        ScalarDataPoint value = interpolation.compute(x);
        TestSupport::near(value.x(), x);
        TestSupport::near(value.y(), 2 * x + 1);
    }
}

void LagrangeTest::changing_coefficients() {
    RAMDataSet<> data({{0, 0}, {1, 2}, {3, 0}});
    Lagrange interpolation(data);
    TestSupport::near(interpolation.compute(0.5).y(), 1.25);
    TestSupport::near(interpolation.compute(2).y(), 2);
    TestSupport::near(interpolation.compute(0.25).y(), 0.6875);
    TestSupport::near(interpolation.compute(1).y(), 2);
}


static void ram_only() {
    if (std::is_constructible_v<Lagrange, DiskDataSet<>&>)
        throw std::runtime_error("Lagrange accepts a DiskDataSet<>");
}

static void singleton() {
    RAMDataSet<> data({{1,1}});
    Lagrange interpolation(data);
    TestSupport::near(interpolation.compute(1).y(), 1);
}

void LagrangeTest::ram_cases() { ram_only(); singleton(); }