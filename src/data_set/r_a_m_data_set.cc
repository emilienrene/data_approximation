/// @file src/data_set/r_a_m_data_set.cc
/* -------------------------------------------------------------------------- */
#include "data_set/r_a_m_data_set.hh"
#include <cmath>
#include <stdexcept>

/* -------------------------------------------------------------------------- */

RAMDataSet::RAMDataSet(std::vector<DataPoint> points) : data(std::move(points)) {
    for (std::size_t i = 1; i < data.size(); ++i) {
        if (data[i-1].x() >= data[i].x())
            throw std::invalid_argument("Expected samples sorted by distinct x");
    }
}

/* -------------------------------------------------------------------------- */

std::size_t RAMDataSet::size() const { return data.size(); }

/* -------------------------------------------------------------------------- */

DataPoint RAMDataSet::get_point(std::size_t index) const { return data.at(index); }

/* -------------------------------------------------------------------------- */

Interval RAMDataSet::get_sample_interval(double x) const {
    return DataSet::get_sample_interval(x);
}

/* -------------------------------------------------------------------------- */

std::size_t RAMDataSet::interval_index(double x) const {
    return DataSet::interval_index(x);
}

std::pair<std::size_t, std::size_t> RAMDataSet::sample_indices(Interval range) const {
    return DataSet::sample_indices(range);
}

/* -------------------------------------------------------------------------- */

Interval RAMDataSet::get_bounds() const {
    return DataSet::get_bounds();
}

/* -------------------------------------------------------------------------- */
