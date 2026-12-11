#ifndef DATASETIMPLEMENTATIONDEF
#define DATASETIMPLEMENTATIONDEF

#include "data_set/data_set.hh"
#include <algorithm>
#include <cmath>
#include <stdexcept>

template<std::size_t N, std::size_t M>
DataSet<N, M>::~DataSet() = default;

template<std::size_t N, std::size_t M>
std::vector<DataPoint<N, M>> DataSet<N, M>::read_intervals(std::size_t first, std::size_t count) const {
    const auto knots = size();
    const auto intervals = knots ? knots - 1 : 0;
    if (first > intervals) throw std::out_of_range("Sample interval index");
    count = std::min(count, intervals - first);
    if (!count) return {};
    std::vector<DataPoint<N, M>> block;
    block.reserve(count + 1);
    for (std::size_t i = 0; i <= count; ++i)
        block.push_back(get_point(first + i));
    return block;
}

template<std::size_t N, std::size_t M>
std::size_t DataSet<N, M>::sorted_sample_bound(typename DataPoint<N, M>::Input x, bool upper) const
{
    std::size_t first = 0, end = size();
    while (first < end)
    {
        auto mid = first + (end - first) / 2;
        auto sample = get_point(mid).x();
        if (sample < x || (upper && sample == x))
            first = mid + 1;
        else
            end = mid;
    }
    return first;
}

template<std::size_t N, std::size_t M>
std::pair<std::size_t, std::size_t> DataSet<N, M>::sample_indices(Interval<N, M> range) const {
    return {sorted_sample_bound(range.leftBound().x(), false),
            sorted_sample_bound(range.rightBound().x(), true)};
}

template<std::size_t N, std::size_t M>
Interval<N, M> DataSet<N, M>::get_bounds() const {
    if (!size()) throw std::out_of_range("Empty dataset");
    return {get_point(0), get_point(size() - 1)};
}

template<std::size_t N, std::size_t M>
std::size_t DataSet<N, M>::interval_index(typename DataPoint<N, M>::Input x) const {
    if constexpr (N > 1) {
        for (double coordinate : x)
            if (!std::isfinite(coordinate)) throw std::out_of_range("Non-finite query coordinate");
    }
    auto bounds = get_bounds();
    if (!(bounds.leftBound().x() <= x && x <= bounds.rightBound().x()))
        throw std::out_of_range("Query outside sample bounds");
    if (size() == 1) return 0;
    return std::min(sorted_sample_bound(x, true) - 1, size() - 2);
}

template<std::size_t N, std::size_t M>
Interval<N, M> DataSet<N, M>::get_sample_interval(typename DataPoint<N, M>::Input x) const {
    auto left = interval_index(x);
    return {get_point(left), get_point(std::min(left + 1, size() - 1))};
}

#endif // DATASETIMPLEMENTATIONDEF
