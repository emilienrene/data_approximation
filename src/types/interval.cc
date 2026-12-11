#ifndef INTERVALIMPLEMENTATIONDEF
#define INTERVALIMPLEMENTATIONDEF

#include "types/interval.hh"
#include <stdexcept>

template<std::size_t N, std::size_t M>
Interval<N, M>::Interval(DataPoint<N, M> left, DataPoint<N, M> right) : leftEndpoint(left), rightEndpoint(right) {
    if (left.x() > right.x())
        throw std::invalid_argument("Range endpoints must be ordered.");
}

template<std::size_t N, std::size_t M>
DataPoint<N, M> Interval<N, M>::leftBound() const noexcept { return leftEndpoint; }
template<std::size_t N, std::size_t M>
DataPoint<N, M> Interval<N, M>::rightBound() const noexcept { return rightEndpoint; }

#endif // INTERVALIMPLEMENTATIONDEF
