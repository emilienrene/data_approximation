/// @file types/spline_row.hh
#ifndef SPLINEROWHEADERDEF
#define SPLINEROWHEADERDEF

#include "types/record.hh"

/// Reduced equation saved for backward substitution on one interval.
struct SplineRow : Record<6> {
    /// Construct and validate the numeric fields in file order.
    explicit SplineRow(const Fields& fields) : Record<6>(fields) { validate(); }

    /// Construct a zero-filled record.
    SplineRow() : SplineRow(Fields{}) {}
};

#endif // SPLINEROWHEADERDEF
