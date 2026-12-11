#ifndef INTERVALHEADERDEF
#define INTERVALHEADERDEF

#include "types/data_point.hh"

/// A closed interval ordered lexicographically by its endpoints' input coordinates.
template<std::size_t N = 1, std::size_t M = 1>
class Interval {
public:
    /**
     * Construct a closed interval, allowing equal endpoint abscissae.
     *
     * @param left Left endpoint.
     * @param right Right endpoint.
     * @throws std::invalid_argument If left lies to the right of right.
     */
    Interval(DataPoint<N, M> left, DataPoint<N, M> right);

    /// @return The left endpoint.
    DataPoint<N, M> leftBound() const noexcept;
    /// @return The right endpoint.
    DataPoint<N, M> rightBound() const noexcept;

private:
    DataPoint<N, M> leftEndpoint;
    DataPoint<N, M> rightEndpoint;
};

#include "types/interval.cc"

#endif // INTERVALHEADERDEF
