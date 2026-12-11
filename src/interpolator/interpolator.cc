#ifndef INTERPOLATORIMPLEMENTATIONDEF
#define INTERPOLATORIMPLEMENTATIONDEF
#include "interpolator/interpolator.hh"

template<std::size_t N, std::size_t M>
Interpolator<N, M>::~Interpolator() = default;

template<std::size_t N, std::size_t M>
std::function<DataPoint<N, M>(typename DataPoint<N, M>::Input)> Interpolator<N, M>::ordered_evaluator(typename DataPoint<N, M>::Input) {
    return [this](typename DataPoint<N, M>::Input x) { return compute(x); };
}

#endif
