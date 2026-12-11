/// @file src/tests/test_dataset.cc
/* -------------------------------------------------------------------------- */
#include "tests/test_dataset.hh"

/* -------------------------------------------------------------------------- */

Interval TestDataSet::get_sample_interval(double x) const {
    if (samples.size() < 2 || x < samples.front().x() || x > samples.back().x()) {
        throw std::out_of_range("Test query has no sample interval.");
    }
    for (std::size_t i = 0; i + 1 < samples.size(); ++i) {
        if (x < samples[i + 1].x() || i + 2 == samples.size()) {
            return Interval{samples[i], samples[i + 1]};
        }
    }
    throw std::out_of_range("Test query has no sample interval.");
}

/* -------------------------------------------------------------------------- */

TestDataSet::TestDataSet(std::initializer_list<DataPoint> points)
    : samples(points) {}

/* -------------------------------------------------------------------------- */

std::size_t TestDataSet::size() const { return samples.size(); }

/* -------------------------------------------------------------------------- */

DataPoint TestDataSet::get_point(std::size_t index) const { return samples.at(index); }

/* -------------------------------------------------------------------------- */

Interval TestDataSet::get_bounds() const { return Interval{samples.front(), samples.back()}; }

/* -------------------------------------------------------------------------- */

std::size_t TestDataSet::interval_index(double x) const {
    return DataSet::interval_index(x);
}

std::pair<std::size_t, std::size_t> TestDataSet::sample_indices(Interval range) const {
    return DataSet::sample_indices(range);
}

/* -------------------------------------------------------------------------- */
