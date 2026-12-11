#ifndef BASISIMPLEMENTATIONDEF
#define BASISIMPLEMENTATIONDEF
#include "basis/basis.hh"

template<std::size_t N, std::size_t M>
Basis<N, M>::Basis(DataSet<N, M>& data)
    : dataSet(data)
{
}

template<std::size_t N, std::size_t M>
Basis<N, M>::~Basis() = default;

#endif
