/// @file types/interval.hh
#ifndef INTERVALHEADERDEF
#define INTERVALHEADERDEF

#include "types/data_point.hh"

/// A closed interval ordered by its endpoint abscissae.
class Interval {
public:
    /**
     * Construct a closed interval, allowing equal endpoint abscissae.
     *
     * @param left Left endpoint.
     * @param right Right endpoint.
     * @throws std::invalid_argument If left lies to the right of right.
     */
    Interval(ScalarDataPoint left, ScalarDataPoint right);

    /// @return The left endpoint.
    ScalarDataPoint leftBound() const noexcept;
    /// @return The right endpoint.
    ScalarDataPoint rightBound() const noexcept;

private:
    /// Left endpoint of the ordered interval.
    ScalarDataPoint leftEndpoint;
    /// Right endpoint of the ordered interval.
    ScalarDataPoint rightEndpoint;
};

#endif // INTERVALHEADERDEF
