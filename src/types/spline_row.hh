#ifndef SPLINEROWHEADERDEF
#define SPLINEROWHEADERDEF

#include "record.hh"

/// Reduced equation saved for backward substitution on one interval.
struct SplineRow : Record<6> {};

#endif // SPLINEROWHEADERDEF
