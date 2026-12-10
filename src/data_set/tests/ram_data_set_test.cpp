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
static_assert(std::is_convertible_v<DiskDataSet*, Streamable<ScalarDataPoint>*>);
static_assert(std::is_convertible_v<SplineCoefficients*, Streamable<SplinePolynomial>*>);

int main() {
    using Point = DataPoint<2, 3>;
    RAMDataSet<2, 3> cloud({Point({1, 9, 3, 4, 5}), Point({2, 0, -1, -2, -3}), Point({2, 5, 8, 9, 10})});
    const DataSet<2, 3>& view = cloud;
    static_assert(std::is_same_v<decltype(view.get_point(0)), Point>);
    assert(view.size() == 3);
    const auto sample = view.get_point(1);
    assert(sample.input(0) == 2 && sample.input(1) == 0);
    assert(sample.output(0) == -1 && sample.output(1) == -2 && sample.output(2) == -3);
    TestSupport::throws<std::out_of_range>([&] { view.get_point(3); });

    const auto bounds = view.get_bounds();
    assert(bounds.leftBound().input(1) == 9 && bounds.rightBound().output(2) == 10);
    assert(view.interval_index({1, 10}) == 0);
    assert(view.interval_index({2, 0}) == 1 && view.interval_index({2, 5}) == 1);
    const auto bracket = view.get_sample_interval({2, 1});
    assert(bracket.leftBound().output(2) == -3 && bracket.rightBound().input(1) == 5);
    const auto indices = view.sample_indices(bracket);
    assert(indices.first == 1 && indices.second == 3);
    const auto block = view.read_intervals(1, 10);
    assert(block.size() == 2 && block.back().output(2) == 10);
    TestSupport::throws<std::out_of_range>([&] { view.interval_index({2, 6}); });
    TestSupport::throws<std::out_of_range>([&] {
        view.interval_index({1, std::numeric_limits<double>::quiet_NaN()});
    });
    TestSupport::throws<std::invalid_argument>([&] {
        RAMDataSet<2, 3> duplicate({sample, Point({2, 0, 4, 5, 6})});
    });
    TestSupport::throws<std::invalid_argument>([&] {
        Interval<2, 3> reversed(bracket.rightBound(), bracket.leftBound());
    });

    using VectorPoint = DataPoint<1, 2>;
    TestSupport::throws<std::invalid_argument>([] {
        RAMDataSet<1, 2> invalid({VectorPoint({2, 1, 2}), VectorPoint({1, 3, 4})});
    });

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
