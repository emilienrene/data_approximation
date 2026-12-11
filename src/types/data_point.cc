#ifndef DATAPOINTIMPLEMENTATIONDEF
#define DATAPOINTIMPLEMENTATIONDEF

#include "data_point.hh"
#include <stdexcept>
#include <algorithm>

template<std::size_t N, std::size_t M>
DataPoint<N, M>::DataPoint() : DataPoint(Fields{}) {}

template<std::size_t N, std::size_t M>
template<std::size_t FieldCount, std::enable_if_t<FieldCount == 2 && N == 1 && M == 1, int>>
DataPoint<N, M>::DataPoint(double x, double y) : DataPoint(Fields{x, y}) {}

template<std::size_t N, std::size_t M>
DataPoint<N, M>::DataPoint(const Fields& fields) : Storage{fields} {
    this->validate();
}

template<std::size_t N, std::size_t M>
double DataPoint<N, M>::input(std::size_t index) const {
    if (index >= N) throw std::out_of_range("Point input index");
    return data()[index];
}

template<std::size_t N, std::size_t M>
double DataPoint<N, M>::output(std::size_t index) const {
    if (index >= M) throw std::out_of_range("Point output index");
    return data()[N + index];
}

template<std::size_t N, std::size_t M>
auto DataPoint<N, M>::x() const noexcept -> Input {
    if constexpr (N == 1) {
        return data()[0];
    } else {
        Input coordinates;
        std::copy_n(data(), N, coordinates.begin());
        return coordinates;
    }
}

template<std::size_t N, std::size_t M>
auto DataPoint<N, M>::y() const noexcept -> Output {
    if constexpr (M == 1) {
        return data()[N];
    } else {
        Output values;
        std::copy_n(data() + N, M, values.begin());
        return values;
    }
}

#endif // DATAPOINTIMPLEMENTATIONDEF
