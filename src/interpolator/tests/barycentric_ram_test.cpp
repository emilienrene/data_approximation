/// @file src/interpolator/tests/barycentric_ram_test.cpp
/* -------------------------------------------------------------------------- */
#include "data_set/disk_data_set.hh"
#include "data_set/r_a_m_data_set.hh"
#include "interpolator/barycentric.hh"
#include "tests/test_support.hh"
#include <type_traits>

/* -------------------------------------------------------------------------- */

static void ram_only() {
    if (std::is_constructible_v<Barycentric, DiskDataSet&>)
        throw std::runtime_error("Barycentric accepts a DiskDataSet");
}

/* -------------------------------------------------------------------------- */

static void large_interval() {
    std::vector<DataPoint> points;
    for (int i = 0; i < 600; ++i) points.push_back({double(i), double(2*i+1)});
    RAMDataSet data(std::move(points));
    Barycentric global(data);
    for (double x : {299.25, 299.75})
        TestSupport::near(global.compute(x).y(), 2*x+1, 1e-11);
    global.compute_coefficients();
    TestSupport::near(global.compute(300.5).y(), 602, 1e-11);
}

/* -------------------------------------------------------------------------- */

int main(int argc, char** argv) {
    return TestSupport::run(argc, argv, {{"ram_only", ram_only}, {"large_interval", large_interval}});
}

/* -------------------------------------------------------------------------- */
