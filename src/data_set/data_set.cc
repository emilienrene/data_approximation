/// @file src/data_set/data_set.cc
/* -------------------------------------------------------------------------- */
#include "data_set/data_set.hh"
#include <algorithm>
#include <stdexcept>

/* -------------------------------------------------------------------------- */

DataSet::~DataSet() = default;

/* -------------------------------------------------------------------------- */

static std::size_t sorted_sample_bound(const DataSet &data, double x, bool upper)
{
    std::size_t first = 0, end = data.size();
    while (first < end)
    {
        auto mid = first + (end - first) / 2;
        auto sample = data.get_point(mid).x();
        if (sample < x || (upper && sample == x))
            first = mid + 1;
        else
            end = mid;
    }
    return first;
}

std::pair<std::size_t, std::size_t> DataSet::sample_indices(Interval range) const {
    return {sorted_sample_bound(*this, range.leftBound().x(), false),
            sorted_sample_bound(*this, range.rightBound().x(), true)};
}

/* -------------------------------------------------------------------------- */

Interval DataSet::get_bounds() const {
    if (!size()) throw std::out_of_range("Empty dataset");
    return {get_point(0), get_point(size() - 1)};
}

/* -------------------------------------------------------------------------- */

std::size_t DataSet::interval_index(double x) const {
    auto bounds = get_bounds();
    if (!(bounds.leftBound().x() <= x && x <= bounds.rightBound().x()))
        throw std::out_of_range("Query outside sample bounds");
    if (size() == 1) return 0;
    return std::min(sorted_sample_bound(*this, x, true) - 1, size() - 2);
}

/* -------------------------------------------------------------------------- */

Interval DataSet::get_sample_interval(double x) const {
    auto left = interval_index(x);
    return {get_point(left), get_point(std::min(left + 1, size() - 1))};
}

/* -------------------------------------------------------------------------- */
