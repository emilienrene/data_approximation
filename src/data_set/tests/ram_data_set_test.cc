#include "data_set/tests/ram_data_set_test.hh"
#include "data_set/r_a_m_data_set.hh"
#include "tests/test_support.hh"
#include "data_set/disk_data_set.hh"
#include "streamable/spline_coefficients.hh"
#include <type_traits>
#include <limits>

static_assert(std::is_abstract_v<DataSet<>>);
static_assert(std::is_abstract_v<Streamable<ScalarDataPoint>>);
static_assert(!std::is_base_of_v<Streamable<ScalarDataPoint>, DataSet<>>);
static_assert(!std::is_base_of_v<Streamable<ScalarDataPoint>, RAMDataSet<>>);
static_assert(std::is_convertible_v<DiskDataSet<>*, Streamable<ScalarDataPoint>*>);
static_assert(std::is_convertible_v<SplineCoefficients*, Streamable<SplinePolynomial>*>);

void RAMDataSetTest::run() {
    const double nan = std::numeric_limits<double>::quiet_NaN();
    const double inf = std::numeric_limits<double>::infinity();
    for (double invalid : {nan, inf, -inf}) {
        TestSupport::throws<std::invalid_argument>([&] { ScalarDataPoint{invalid, 0}; });
        TestSupport::throws<std::invalid_argument>([&] { ScalarDataPoint{0, invalid}; });
    }
    TestSupport::throws<std::invalid_argument>([] { Interval<>{{2, 0}, {1, 0}}; });
    Interval<> singleton{{2, 3}, {2, -1}};
    assert(singleton.leftBound().y() == 3 && singleton.rightBound().y() == -1);
    RAMDataSet<> ram({{1,1},{2,4},{3,9}});
    const DataSet<>& data = ram;
    assert(data.size() == 3 && data.get_bounds().leftBound().x() == 1);
    auto tail = data.read_intervals(1, 8);
    assert(tail.size() == 2 && tail.front().x() == 2 && tail.back().x() == 3);
    assert(data.read_intervals(0, 0).empty() && data.read_intervals(2, 1).empty());
    TestSupport::throws<std::out_of_range>([&] { data.read_intervals(3, 1); });
    assert(data.get_sample_interval(2).rightBound().x() == 3);
    assert(data.get_sample_interval(3).leftBound().x() == 2);
    TestSupport::throws<std::out_of_range>([&] { data.get_point(3); });
    TestSupport::throws<std::out_of_range>([&] { data.get_sample_interval(0); });
    TestSupport::throws<std::invalid_argument>([] {
        RAMDataSet<> invalid({{2,0},{1,0}});
    });
}