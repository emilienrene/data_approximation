/// @file src/data_set/disk_data_set.cc
/* -------------------------------------------------------------------------- */
#include "data_set/disk_data_set.hh"
#include <algorithm>

static_assert(sizeof(DataPoint) == 2 * sizeof(double));

/* -------------------------------------------------------------------------- */

DiskDataSet::DiskDataSet(const std::string &filePath, Interval range, std::size_t chunkIntervals)
    : reader(filePath), length(reader.record_count()), chunkIntervals(chunkIntervals)
{
    if (!chunkIntervals)
        throw std::invalid_argument("Disk chunk size must be positive");
    auto [first, end] = sample_indices(range);
    // sample_indices searched the whole file. Cached indices now refer to the selected view.
    cachedKnots.clear();
    offset = first;
    length = end - first;
}

/* -------------------------------------------------------------------------- */

DataPoint DiskDataSet::get_point(std::size_t index) const
{
    if (index >= length)
        throw std::out_of_range("Sample index");
    if (index >= cachedFirst && index - cachedFirst < cachedKnots.size())
        return cachedKnots[index - cachedFirst];

    if (length == 1)
    {
        DataPoint singleton;
        reader.read_records(offset, 1, &singleton);
        cachedKnots = {singleton};
        cachedFirst = 0;
    }
    else
    {
        // The final knot belongs to the last interval, even at an exact block boundary.
        const auto interval = std::min(index, length - 2);
        const auto first = interval - interval % chunkIntervals;
        cachedKnots = read_intervals(first, chunkIntervals);
        cachedFirst = first;
    }
    return cachedKnots[index - cachedFirst];
}

/* -------------------------------------------------------------------------- */

std::size_t DiskDataSet::interval_index(double x) const
{
    if (cachedKnots.empty() || !(cachedKnots.front().x() <= x && x <= cachedKnots.back().x()))
        return DataSet::interval_index(x);
    if (length == 1)
        return 0;
    auto right = std::upper_bound(cachedKnots.begin(), cachedKnots.end(), x,
                                  [](double x, const DataPoint &knot)
                                  { return x < knot.x(); });
    auto left = cachedFirst + static_cast<std::size_t>(right - cachedKnots.begin()) - 1;
    return std::min(left, length - 2);
}

/* -------------------------------------------------------------------------- */

std::vector<DataPoint> DiskDataSet::read_intervals(std::size_t first, std::size_t count) const
{
    const auto intervals = interval_count();
    if (first > intervals)
        throw std::out_of_range("Spline interval index");
    count = std::min(count, intervals - first);
    if (!count)
        return {};
    // A block read transfers the lookup buffer to its caller. This leaves no
    // second knot vector resident while a sequential consumer processes the block.
    std::vector<DataPoint> knots;
    knots.swap(cachedKnots);
    if (first >= cachedFirst && first - cachedFirst < knots.size())
    {
        const auto skip = first - cachedFirst;
        if (count + 1 <= knots.size() - skip)
        {
            knots.erase(knots.begin(), knots.begin() + skip);
            knots.resize(count + 1);
            return knots;
        }
    }
    knots.resize(count + 1);
    reader.read_records(offset + first, knots.size(), knots.data());
    return knots;
}

/* -------------------------------------------------------------------------- */

std::vector<DataPoint> DiskDataSet::chunk_streamer(std::size_t count)
{
    if (!count)
        throw std::invalid_argument("Chunk size must be positive");
    count = std::min(count, interval_count() - nextInterval);
    auto block = read_intervals(nextInterval, count);
    nextInterval += count;
    return block;
}

/* -------------------------------------------------------------------------- */

std::size_t DiskDataSet::size() const { return length; }

/* -------------------------------------------------------------------------- */

std::size_t DiskDataSet::interval_count() const { return length ? length - 1 : 0; }

/* -------------------------------------------------------------------------- */

Interval DiskDataSet::get_sample_interval(double x) const
{
    return DataSet::get_sample_interval(x);
}

std::pair<std::size_t, std::size_t> DiskDataSet::sample_indices(Interval range) const
{
    return DataSet::sample_indices(range);
}

/* -------------------------------------------------------------------------- */

Interval DiskDataSet::get_bounds() const
{
    return DataSet::get_bounds();
}

/* -------------------------------------------------------------------------- */

void DiskDataSet::rewind() { nextInterval = 0; }

/* -------------------------------------------------------------------------- */
