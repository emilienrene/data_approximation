#ifndef DISKDATASETIMPLEMENTATIONDEF
#define DISKDATASETIMPLEMENTATIONDEF
#include "data_set/disk_data_set.hh"
#include <algorithm>
#include "record_parser/binary_parser.hh"

template <std::size_t N, std::size_t M>
DiskDataSet<N, M>::DiskDataSet(const std::string &filePath, Interval<N, M> range, std::size_t chunkIntervals)
    : DiskDataSet(std::make_unique<BinaryParser<DataPoint<N, M>>>(filePath), range, chunkIntervals) {}

template <std::size_t N, std::size_t M>
DiskDataSet<N, M>::DiskDataSet(std::unique_ptr<RecordParser<DataPoint<N, M>>> parser, Interval<N, M> range,
                               std::size_t chunkIntervals)
    : reader(std::move(parser)), length(0), chunkIntervals(chunkIntervals)
{
    if (!chunkIntervals)
        throw std::invalid_argument("Disk chunk size must be positive");
    if (!reader)
        throw std::invalid_argument("Missing dataset parser");
    length = reader->record_count();
    auto [first, end] = sample_indices(range);
    cachedKnots.clear();
    offset = first;
    length = end - first;
}

template <std::size_t N, std::size_t M>
DataPoint<N, M> DiskDataSet<N, M>::get_point(std::size_t index) const
{
    if (index >= length)
        throw std::out_of_range("Sample index");
    if (index >= cachedFirst && index - cachedFirst < cachedKnots.size())
        return cachedKnots[index - cachedFirst];

    if (length == 1)
    {
        DataPoint<N, M> singleton;
        reader->read_records(offset, 1, &singleton);
        cachedKnots = {singleton};
        cachedFirst = 0;
    }
    else
    {
        const auto interval = std::min(index, length - 2);
        const auto first = interval - interval % chunkIntervals;
        cachedKnots = read_intervals(first, chunkIntervals);
        cachedFirst = first;
    }
    return cachedKnots[index - cachedFirst];
}

template <std::size_t N, std::size_t M>
std::size_t DiskDataSet<N, M>::interval_index(typename DataPoint<N, M>::Input x) const
{
    if (cachedKnots.empty() || !(cachedKnots.front().x() <= x && x <= cachedKnots.back().x()))
        return DataSet<N, M>::interval_index(x);
    if (length == 1)
        return 0;
    auto right = std::upper_bound(cachedKnots.begin(), cachedKnots.end(), x,
                                  [](typename DataPoint<N, M>::Input x, const DataPoint<N, M> &knot)
                                  { return x < knot.x(); });
    auto left = cachedFirst + static_cast<std::size_t>(right - cachedKnots.begin()) - 1;
    return std::min(left, length - 2);
}

template <std::size_t N, std::size_t M>
std::vector<DataPoint<N, M>> DiskDataSet<N, M>::read_intervals(std::size_t first, std::size_t count) const
{
    const auto intervals = interval_count();
    if (first > intervals)
        throw std::out_of_range("Spline interval index");
    count = std::min(count, intervals - first);
    if (!count)
        return {};
    std::vector<DataPoint<N, M>> knots;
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
    reader->read_records(offset + first, knots.size(), knots.data());
    return knots;
}

template <std::size_t N, std::size_t M>
std::vector<DataPoint<N, M>> DiskDataSet<N, M>::chunk_streamer(std::size_t count)
{
    if (!count)
        throw std::invalid_argument("Chunk size must be positive");
    count = std::min(count, interval_count() - nextInterval);
    auto block = read_intervals(nextInterval, count);
    nextInterval += count;
    return block;
}

template <std::size_t N, std::size_t M>
std::size_t DiskDataSet<N, M>::size() const { return length; }

template <std::size_t N, std::size_t M>
std::size_t DiskDataSet<N, M>::interval_count() const { return length ? length - 1 : 0; }

template <std::size_t N, std::size_t M>
Interval<N, M> DiskDataSet<N, M>::get_sample_interval(typename DataPoint<N, M>::Input x) const
{
    return DataSet<N, M>::get_sample_interval(x);
}

template <std::size_t N, std::size_t M>
std::pair<std::size_t, std::size_t> DiskDataSet<N, M>::sample_indices(Interval<N, M> range) const
{
    return DataSet<N, M>::sample_indices(range);
}

template <std::size_t N, std::size_t M>
Interval<N, M> DiskDataSet<N, M>::get_bounds() const
{
    return DataSet<N, M>::get_bounds();
}

template <std::size_t N, std::size_t M>
void DiskDataSet<N, M>::rewind() { nextInterval = 0; }

#endif
