#pragma once
#include "data_set.hh"
#include <utility>

std::pair<std::size_t, std::size_t> sorted_sample_indices(const DataSet& data, Interval range);
Interval sorted_sample_bounds(const DataSet& data);
Interval sorted_sample_interval(const DataSet& data, double x);
