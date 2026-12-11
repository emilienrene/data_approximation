#ifndef TENSOROPERATIONSIMPLEMENTATIONDEF
#define TENSOROPERATIONSIMPLEMENTATIONDEF

#include "../data_set/r_a_m_data_set.hh"
#include <algorithm>
#include <ostream>
#include <memory>
#include <stdexcept>

namespace tensor_interpolation {
// Samples are already lexicographically sorted. Validate both the shape and
// the position of every tuple before addressing the data with tensor strides.
template<std::size_t N, std::size_t M>
std::array<std::vector<double>, N> axes(const DataSet<N, M>& data) {
    if (!data.size()) throw std::invalid_argument("Interpolation requires samples");
    std::array<std::vector<double>, N> result;
    for (std::size_t i = 0; i < data.size(); ++i) {
        const auto point = data.get_point(i);
        for (std::size_t d = 0; d < N; ++d) {
            auto& axis = result[d];
            if (axis.empty() || point.input(d) > axis.back()) axis.push_back(point.input(d));
        }
    }
    std::size_t count = 1;
    for (const auto& axis : result) {
        if (count > data.size() / axis.size())
            throw std::invalid_argument("Incomplete tensor grid");
        count *= axis.size();
    }
    if (count != data.size()) throw std::invalid_argument("Incomplete tensor grid");
    for (std::size_t i = 0; i < count; ++i) {
        auto index = i;
        const auto point = data.get_point(i);
        for (std::size_t d = N; d-- > 0;) {
            const auto& axis = result[d];
            if (axis[index % axis.size()] != point.input(d))
                throw std::invalid_argument("Samples must form a complete ordered tensor grid");
            index /= axis.size();
        }
    }
    return result;
}

template<std::size_t N, std::size_t M>
std::vector<std::array<double, M>> ordinates(const DataSet<N, M>& data) {
    std::vector<std::array<double, M>> result(data.size());
    for (std::size_t i = 0; i < data.size(); ++i)
        std::copy_n(data.get_point(i).data() + N, M, result[i].begin());
    return result;
}

// Each scalar basis borrows its axis dataset. Keep the owner with the basis
// so copying a fit also preserves the lifetime of its knots.
template<class Basis, std::size_t N, std::size_t M>
auto fit_bases(const DataSet<N, M>& data) {
    std::vector<std::pair<std::shared_ptr<RAMDataSet<>>, Basis>> result;
    result.reserve(N);
    for (const auto& axis : axes(data)) {
        std::vector<ScalarDataPoint> knots;
        knots.reserve(axis.size());
        for (double x : axis) knots.emplace_back(x, 0);
        auto line = std::make_shared<RAMDataSet<>>(std::move(knots));
        result.emplace_back(line, Basis(*line));
    }
    return result;
}

template<std::size_t N>
std::array<double, N> coordinates(typename DataPoint<N, 1>::Input x) {
    if constexpr (N == 1) return {x};
    else return x;
}

template<std::size_t N, std::size_t M>
DataPoint<N, M> weighted_sum(const std::array<double, N>& query,
                             const std::array<std::vector<double>, N>& weights,
                             const std::vector<std::array<double, M>>& coefficients) {
    std::array<long double, M> total{};
    for (std::size_t i = 0; i < coefficients.size(); ++i) {
        long double weight = 1;
        auto index = i;
        for (std::size_t d = N; d-- > 0;) {
            weight *= weights[d][index % weights[d].size()];
            index /= weights[d].size();
        }
        for (std::size_t m = 0; m < M; ++m) total[m] += weight * coefficients[i][m];
    }
    typename DataPoint<N, M>::Fields fields;
    std::copy(query.begin(), query.end(), fields.begin());
    std::copy(total.begin(), total.end(), fields.begin() + N);
    return DataPoint<N, M>(fields);
}

template<std::size_t N, std::size_t M, class Bases>
DataPoint<N, M> evaluate(typename DataPoint<N, M>::Input x, Bases& bases,
                          const std::vector<std::array<double, M>>& coefficients) {
    const auto query = coordinates<N>(x);
    std::array<std::vector<double>, N> weights;
    for (std::size_t d = 0; d < N; ++d)
        weights[d] = bases[d].second.evaluate_basis(query[d]);
    return weighted_sum(query, weights, coefficients);
}

template<std::size_t N, std::size_t M>
void write_node_header(std::ostream& out) {
    for (std::size_t d = 0; d < N; ++d) {
        if (d) out << ',';
        out << 'x';
        if constexpr (N > 1) out << d;
    }
    for (std::size_t m = 0; m < M; ++m) {
        out << ",coefficient";
        if constexpr (M > 1) out << m;
    }
}

template<std::size_t N, std::size_t M>
void write_node(std::ostream& out, const DataPoint<N, M>& point, const std::array<double, M>& values) {
    for (std::size_t d = 0; d < N; ++d) {
        if (d) out << ',';
        out << point.input(d);
    }
    for (double value : values) out << ',' << value;
}
} // namespace tensor_interpolation

#endif
