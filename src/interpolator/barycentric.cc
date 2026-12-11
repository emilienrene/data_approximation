#ifndef BARYCENTRICIMPLEMENTATIONDEF
#define BARYCENTRICIMPLEMENTATIONDEF

#include "barycentric.hh"
#include "tensor_operations.cc"

template<std::size_t N, std::size_t M>
Barycentric<N, M>::Barycentric(RAMDataSet<N, M>& data) : dataSet(data) {
    compute_coefficients();
}

template<std::size_t N, std::size_t M>
void Barycentric<N, M>::compute_coefficients() {
    auto nextBases = tensor_interpolation::fit_bases<BarycentricBasis>(dataSet);
    auto next = tensor_interpolation::ordinates(dataSet);
    bases.swap(nextBases);
    coefficients.swap(next);
}

template<std::size_t N, std::size_t M>
DataPoint<N, M> Barycentric<N, M>::compute(typename DataPoint<N, M>::Input x) {
    return tensor_interpolation::evaluate<N, M>(x, bases, coefficients);
}

template<std::size_t N, std::size_t M>
void Barycentric<N, M>::write_coefficients(std::ostream& output) const {
    tensor_interpolation::write_node_header<N, M>(output);
    for (std::size_t d = 0; d < N; ++d) {
        output << ",weight_sign";
        if constexpr (N > 1) output << d;
        output << ",log_abs_weight";
        if constexpr (N > 1) output << d;
    }
    output << '\n';
    for (std::size_t i = 0; i < coefficients.size(); ++i) {
        tensor_interpolation::write_node(output, dataSet.get_point(i), coefficients[i]);
        std::size_t stride = coefficients.size();
        for (const auto& axis : bases) {
            const auto length = axis.first->size();
            stride /= length;
            const auto node = (i / stride) % length;
            output << ',' << (node % 2 ? -1 : 1) << ',' << axis.second.log_weight(node);
        }
        output << '\n';
    }
}

#endif
