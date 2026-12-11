#ifndef RAMDATASETIMPLEMENTATIONDEF
#define RAMDATASETIMPLEMENTATIONDEF
#include "data_set/r_a_m_data_set.hh"
#include <cmath>
#include <stdexcept>

template <std::size_t N, std::size_t M>
RAMDataSet<N, M>::RAMDataSet(std::vector<DataPoint<N, M>> points) : data(std::move(points))
{
    for (std::size_t i = 1; i < data.size(); ++i)
    {
        if (data[i - 1].x() >= data[i].x())
            throw std::invalid_argument("Expected samples sorted by distinct x");
    }
}

template <std::size_t N, std::size_t M>
static std::vector<DataPoint<N, M>> load_points(RecordParser<DataPoint<N, M>> &parser)
{
    std::vector<DataPoint<N, M>> points;
    while (auto point = parser.readNext())
        points.push_back(*point);
    return points;
}

template <std::size_t N, std::size_t M>
RAMDataSet<N, M>::RAMDataSet(RecordParser<DataPoint<N, M>> &parser) : RAMDataSet(load_points(parser)) {}

template <std::size_t N, std::size_t M>
std::size_t RAMDataSet<N, M>::size() const { return data.size(); }

template <std::size_t N, std::size_t M>
DataPoint<N, M> RAMDataSet<N, M>::get_point(std::size_t index) const { return data.at(index); }

#endif
