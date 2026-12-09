/// @file src/interpolator/tests/lagrange_ram_test.cpp
/* -------------------------------------------------------------------------- */
#include "data_set/disk_data_set.hh"
#include "data_set/r_a_m_data_set.hh"
#include "interpolator/lagrange.hh"
#include "tests/test_support.hh"
#include <type_traits>

/* -------------------------------------------------------------------------- */

static void ram_only() {
    if (std::is_constructible_v<Lagrange, DiskDataSet&>)
        throw std::runtime_error("Lagrange accepts a DiskDataSet");
}

/* -------------------------------------------------------------------------- */

static void singleton() {
    RAMDataSet data({{1,1}});
    Lagrange interpolation(data);
    TestSupport::near(interpolation.compute(1).y(), 1);
}

/* -------------------------------------------------------------------------- */

int main(int argc, char** argv) {
    return TestSupport::run(argc, argv, {{"ram_only", ram_only}, {"singleton", singleton}});
}

/* -------------------------------------------------------------------------- */
