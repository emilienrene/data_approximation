#ifndef LAGRANGEIMPLEMENTATIONDEF
#define LAGRANGEIMPLEMENTATIONDEF

#include "lagrange.hh"
#include "tensor_operations.cc"

template<std::size_t N, std::size_t M>
Lagrange<N, M>::Lagrange(RAMDataSet<N, M>& data) : dataSet(data) {
    compute_coefficients();
}

template<std::size_t N, std::size_t M>
void Lagrange<N, M>::compute_coefficients() {
    auto nextBases = tensor_interpolation::fit_bases<LagrangeBasis>(dataSet);
    auto next = tensor_interpolation::ordinates(dataSet);
    bases.swap(nextBases);
    coefficients.swap(next);
}

template<std::size_t N, std::size_t M>
DataPoint<N, M> Lagrange<N, M>::compute(typename DataPoint<N, M>::Input x) {
    return tensor_interpolation::evaluate<N, M>(x, bases, coefficients);
}

template<std::size_t N, std::size_t M>
void Lagrange<N, M>::write_coefficients(std::ostream& output) const {
    tensor_interpolation::write_node_header<N, M>(output);
    output << '\n';
    for (std::size_t i = 0; i < coefficients.size(); ++i) {
        tensor_interpolation::write_node(output, dataSet.get_point(i), coefficients[i]);
        output << '\n';
    }
}

#endif
