#include "r_a_m_data_set.hh"
#include <cmath>
#include <stdexcept>

RAMDataSet::RAMDataSet(std::vector<DataPoint> points) : data(std::move(points)) {
    for (std::size_t i = 0; i < data.size(); ++i) {
        if (!std::isfinite(data[i].x) || !std::isfinite(data[i].y) ||
            (i && data[i-1].x >= data[i].x))
            throw std::invalid_argument("Expected finite samples sorted by distinct x");
    }
}
