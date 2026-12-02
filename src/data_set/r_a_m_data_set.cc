#include "r_a_m_data_set.hh"
#include "sorted_samples.hh"
#include <cmath>
#include <stdexcept>

RAMDataSet::RAMDataSet(std::vector<DataPoint> points, Interval range) : data(std::move(points)) {
    for (std::size_t i = 0; i < data.size(); ++i) {
        if (!std::isfinite(data[i].x) || !std::isfinite(data[i].y) ||
            (i && data[i-1].x >= data[i].x))
            throw std::invalid_argument("Expected finite samples sorted by distinct x");
    }
    auto [first, end] = sorted_sample_indices(*this, range);
    data.erase(data.begin() + end, data.end());
    data.erase(data.begin(), data.begin() + first);
}

Interval RAMDataSet::get_bounds() const { return sorted_sample_bounds(*this); }
Interval RAMDataSet::get_sample_interval(double x) const { return sorted_sample_interval(*this, x); }
