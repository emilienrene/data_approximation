#include "data_set/r_a_m_data_set.hh"
#include "tests/test_support.hh"

#include "data_set/disk_data_set.hh"
#include "streamable/spline_coefficients.hh"
#include <type_traits>

static_assert(std::is_abstract_v<DataSet>);
static_assert(std::is_abstract_v<Streamable<DataPoint>>);
static_assert(!std::is_base_of_v<Streamable<DataPoint>, DataSet>);
static_assert(!std::is_base_of_v<Streamable<DataPoint>, RAMDataSet>);
static_assert(std::is_convertible_v<DiskDataSet*, Streamable<DataPoint>*>);
static_assert(std::is_convertible_v<SplineCoefficients*, Streamable<SplinePolynomial>*>);

int main() {
    RAMDataSet ram({{1,1},{2,4},{3,9}});
    const DataSet& data = ram;
    assert(data.size() == 3 && data.get_bounds().leftBound.x == 1);
    assert(data.get_sample_interval(2).rightBound.x == 3);
    assert(data.get_sample_interval(3).leftBound.x == 2);
    TestSupport::throws<std::out_of_range>([&] { data.get_point(3); });
    TestSupport::throws<std::out_of_range>([&] { data.get_sample_interval(0); });
    TestSupport::throws<std::invalid_argument>([] {
        RAMDataSet invalid({{2,0},{1,0}});
    });
}
