/// @file include/types/interval.hh
#ifndef INTERVALHEADERDEF
#define INTERVALHEADERDEF

/* -------------------------------------------------------------------------- */
#include "types/data_point.hh"

/// A closed interval ordered by its endpoint abscissae.
class Interval
{

    /* ------------------------------------------------------------------------ */
    /* Methods                                                                  */
    /* ------------------------------------------------------------------------ */

public:
    /// Construct a closed interval, allowing equal endpoint abscissae.
    /// @param left Left endpoint.
    /// @param right Right endpoint.
    /// @throws std::invalid_argument If left lies to the right of right.
    Interval(DataPoint left, DataPoint right);

    /// @return The left endpoint.
    DataPoint leftBound() const noexcept;
    /// @return The right endpoint.
    DataPoint rightBound() const noexcept;

    /* ------------------------------------------------------------------------ */
    /* Members                                                                  */
    /* ------------------------------------------------------------------------ */

private:
    DataPoint leftEndpoint;
    DataPoint rightEndpoint;
};

/* -------------------------------------------------------------------------- */
#endif // INTERVALHEADERDEF
