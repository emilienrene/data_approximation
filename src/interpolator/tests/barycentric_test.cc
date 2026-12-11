#include "interpolator/tests/barycentric_test.hh"
#include "data_set/disk_data_set.hh"
#include "data_set/r_a_m_data_set.hh"
#include "interpolator/barycentric.hh"
#include "tests/test_support.hh"
#include <type_traits>

void BarycentricTest::polynomial_reproduction() {
    RAMDataSet<> data({{-1, 2}, {0, 1}, {2, 5}, {4, 57}});
    Barycentric interpolation(data);
    for (double x : {-3.0, -1.0, -0.5, 0.0, 0.5, 2.0, 3.0, 4.0, 6.0}) {
        ScalarDataPoint value = interpolation.compute(x);
        TestSupport::near(value.x(), x);
        TestSupport::near(value.y(), x*x*x - 2*x + 1);
    }
}

void BarycentricTest::full_dataset() {
    RAMDataSet<> data({{-1, 100}, {0, 0}, {1, 1}, {3, 9}, {4, 200}});
    Barycentric interpolation(data);
    interpolation.compute_coefficients();
    for (std::size_t i = 0; i < data.size(); ++i) {
        auto point = data.get_point(i);
        TestSupport::near(interpolation.compute(point.x()).y(), point.y());
    }
}

void BarycentricTest::constant_reproduction() {
    RAMDataSet<> data({{0, 7}, {1, 7}, {4, 7}});
    Barycentric interpolation(data);
    for (double x : {3.0, 0.0, 0.25, 4.0, 1.0}) {
        TestSupport::near(interpolation.compute(x).y(), 7);
    }
}


static void ram_only() {
    if (std::is_constructible_v<Barycentric, DiskDataSet<>&>)
        throw std::runtime_error("Barycentric accepts a DiskDataSet<>");
}

static void large_interval() {
    std::vector<ScalarDataPoint> points;
    for (int i = 0; i < 600; ++i) points.push_back({double(i), double(2*i+1)});
    RAMDataSet<> data(std::move(points));
    Barycentric global(data);
    for (double x : {299.25, 299.75})
        TestSupport::near(global.compute(x).y(), 2*x+1, 1e-11);
    global.compute_coefficients();
    TestSupport::near(global.compute(300.5).y(), 602, 1e-11);
}

void BarycentricTest::ram_cases() { ram_only(); large_interval(); }