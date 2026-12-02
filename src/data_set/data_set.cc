#include "sorted_samples.hh"
#include <algorithm>
#include <stdexcept>

DataSet::~DataSet() = default;

static std::size_t sorted_sample_bound(const DataSet &data, double x, bool upper)
{
    std::size_t first = 0, end = data.size();
    while (first < end)
    {
        auto mid = first + (end - first) / 2;
        auto sample = data.get_point(mid).x;
        if (sample < x || (upper && sample == x))
            first = mid + 1;
        else
            end = mid;
    }
    return first;
}

std::pair<std::size_t, std::size_t> sorted_sample_indices(const DataSet &data, Interval range)
{
    if (!(range.leftBound.x <= range.rightBound.x))
        throw std::invalid_argument("Invalid sample range");
    return {sorted_sample_bound(data, range.leftBound.x, false), sorted_sample_bound(data, range.rightBound.x, true)};
}

Interval sorted_sample_bounds(const DataSet &data)
{
    if (!data.size())
        throw std::out_of_range("Empty dataset");
    return {data.get_point(0), data.get_point(data.size() - 1)};
}

Interval sorted_sample_interval(const DataSet &data, double x)
{
    auto ends = data.get_bounds();
    if (!(ends.leftBound.x <= x && x <= ends.rightBound.x))
        throw std::out_of_range("Query outside sample bounds");
    if (data.size() == 1)
        return ends;
    auto left = std::min(sorted_sample_bound(data, x, true) - 1, data.size() - 2);
    return {data.get_point(left), data.get_point(left + 1)};
}
