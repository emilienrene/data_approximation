#include "streamable/streamable.hh"
#include "types/data_point.hh"
#include "streamable/spline_coefficients.hh"

template<class Record>
Streamable<Record>::~Streamable() = default;

template class Streamable<ScalarDataPoint>;
template class Streamable<SplinePolynomial>;
