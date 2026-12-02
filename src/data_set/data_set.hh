#pragma once

#include "../types/interval.hh"
#include <cstddef>

// Read-only view of samples with strictly increasing x coordinates.
class DataSet {
public:
    virtual ~DataSet() = 0;
    virtual std::size_t size() const = 0;
    virtual DataPoint get_point(std::size_t index) const = 0;
    virtual Interval get_sample_interval(double x) const = 0;
    virtual Interval get_bounds() const = 0;
};
