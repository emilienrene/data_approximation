#ifndef DATAPOINTIMPLEMENTATIONDEF
#define DATAPOINTIMPLEMENTATIONDEF

#include "data_point.hh"
#include <cmath>
#include <stdexcept>

template<std::size_t N, std::size_t M>
DataPoint<N, M>::DataPoint() : Storage{} {}

template<std::size_t N, std::size_t M>
template<std::size_t FieldCount, std::enable_if_t<FieldCount == 2 && N == 1 && M == 1, int>>
DataPoint<N, M>::DataPoint(double x, double y) : DataPoint(Fields{x, y}) {}

template<std::size_t N, std::size_t M>
DataPoint<N, M>::DataPoint(const Fields& fields) : Storage{fields} {
    for (double field : fields) {
        if (!std::isfinite(field))
            throw std::invalid_argument("Point coordinates must be finite");
    }
}

template<std::size_t N, std::size_t M>
const double* DataPoint<N, M>::data() const noexcept { return Storage::data(); }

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
double DataPoint<N, M>::x() const noexcept {
    static_assert(N == 1, "Use input(index) for multiple inputs");
    return data()[0];
}

template<std::size_t N, std::size_t M>
double DataPoint<N, M>::y() const noexcept {
    static_assert(M == 1, "Use output(index) for multiple outputs");
    return data()[N];
}

#endif // DATAPOINTIMPLEMENTATIONDEF
