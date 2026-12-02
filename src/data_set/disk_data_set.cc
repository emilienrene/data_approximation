#include "disk_data_set.hh"
#include "sorted_samples.hh"

static_assert(sizeof(DataPoint) == 2 * sizeof(double));

DiskDataSet::DiskDataSet(const std::string& filePath, Interval range)
    : records(filePath), length(records.size()) {
    auto [first, end] = sorted_sample_indices(*this, range);
    offset = first;
    length = end - first;
}

DataPoint DiskDataSet::get_point(std::size_t index) const {
    if (index >= length) throw std::out_of_range("Sample index");
    DataPoint point;
    records.read(offset + index, 1, &point);
    return point;
}

Interval DiskDataSet::get_bounds() const { return sorted_sample_bounds(*this); }
Interval DiskDataSet::get_sample_interval(double x) const { return sorted_sample_interval(*this, x); }

std::vector<DataPoint> DiskDataSet::chunk_streamer(std::size_t count) {
    if (!count) throw std::invalid_argument("Chunk size must be positive");
    if (length < 2 || nextInterval == length - 1) return {};
    auto intervals = std::min(count, length - 1 - nextInterval);
    std::vector<DataPoint> knots(intervals + 1);
    records.read(offset + nextInterval, knots.size(), knots.data());
    nextInterval += intervals;
    return knots;
}
