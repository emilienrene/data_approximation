/// @file src/streamable/streamable.cc
/* -------------------------------------------------------------------------- */
#include "streamable.hh"
#include "../types/data_point.hh"
#include "spline_coefficients.hh"

template<class Record>
Streamable<Record>::~Streamable() = default;

template class Streamable<DataPoint>;
template class Streamable<SplinePolynomial>;

/* -------------------------------------------------------------------------- */
