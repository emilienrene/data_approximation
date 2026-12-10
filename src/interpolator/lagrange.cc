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
    auto axes = tensor_interpolation::axes(dataSet);
    decltype(bases) nextBases;
    for (const auto& axis : axes) {
        std::vector<ScalarDataPoint> knots;
        knots.reserve(axis.size());
        for (double x : axis) knots.emplace_back(x, 0);
        auto line = std::make_shared<RAMDataSet<>>(std::move(knots));
        nextBases.emplace_back(line, LagrangeBasis(*line));
    }
    auto next = tensor_interpolation::ordinates(dataSet);
    bases.swap(nextBases);
    coefficients.swap(next);
}

template<std::size_t N, std::size_t M>
DataPoint<N, M> Lagrange<N, M>::compute(typename DataPoint<N, M>::Input x) {
    const auto query = tensor_interpolation::coordinates<N>(x);
    std::array<std::vector<double>, N> weights;
    for (std::size_t d = 0; d < N; ++d)
        weights[d] = bases[d].second.evaluate_basis(query[d]);
    return tensor_interpolation::weighted_sum(query, weights, coefficients);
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
