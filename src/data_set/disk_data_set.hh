#pragma once
#include "data_set.hh"
#include "../streamable/binary_records.hh"
#include "../streamable/streamable.hh"

// Input is a headerless sequence of finite native double pairs (x, y),
// sorted by strictly increasing x. Only knots inside the closed range are visible.
class DiskDataSet : public DataSet, public Streamable<DataPoint> {
public:
    DiskDataSet(const std::string& filePath, Interval range);
    std::size_t size() const override { return length; }
    DataPoint get_point(std::size_t index) const override;
    Interval get_sample_interval(double x) const override;
    Interval get_bounds() const override;
    // A block of k spline intervals contains k+1 knots, sharing its last knot
    // with the next block. Fewer than two knots yields no intervals.
    std::vector<DataPoint> chunk_streamer(std::size_t count = 4096) override;
    void rewind() override { nextInterval = 0; }
private:
    BinaryRecords<DataPoint> records;
    std::size_t offset{}, length, nextInterval{};
};
