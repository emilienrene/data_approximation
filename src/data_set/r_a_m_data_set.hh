#pragma once
#include "data_set.hh"
#include <vector>

class RAMDataSet : public DataSet {
public:
    RAMDataSet(std::vector<DataPoint> points, Interval range);
    std::size_t size() const override { return data.size(); }
    DataPoint get_point(std::size_t index) const override { return data.at(index); }
    Interval get_sample_interval(double x) const override;
    Interval get_bounds() const override;
private:
    std::vector<DataPoint> data;
};
