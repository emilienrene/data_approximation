#ifndef TENSORSPLINESIMPLEMENTATIONDEF
#define TENSORSPLINESIMPLEMENTATIONDEF

#include "cubic_splines.hh"
#include "../tensor_operations.cc"
#include <limits>

template<std::size_t N, std::size_t M>
CubicSplines<N, M>::CubicSplines(DataSet<N, M>& data)
    : dataSet(data), boundaries(BoundaryConditions::natural()) {
    compute_coefficients();
}

template<std::size_t N, std::size_t M>
template<std::size_t D, std::enable_if_t<D == 1 && N == 1, int>>
CubicSplines<N, M>::CubicSplines(DataSet<N, M>& data, BoundaryConditions conditions)
    : dataSet(data), boundaries(std::move(conditions)) {
    compute_coefficients();
}

template<std::size_t N, std::size_t M>
void CubicSplines<N, M>::compute_coefficients() {
    auto nextAxes = tensor_interpolation::axes(dataSet);
    auto values = tensor_interpolation::ordinates(dataSet);
    std::size_t stride = 1;
    for (std::size_t d = N; d-- > 0;) {
        const auto& axis = nextAxes[d];
        const auto n = axis.size();
        if (n < 2) throw std::invalid_argument("Cubic splines require two knots on each axis");
        // Transform this axis from n ordinates to four powers for each interval.
        // Dimensions to the right have already been transformed.
        const auto lines = values.size() / n;
        if (lines > values.max_size() / 4 / (n - 1))
            throw std::length_error("Spline coefficient tensor too large");
        const auto width = 4 * (n - 1);
        decltype(values) next(lines * width);
        for (std::size_t line = 0; line < lines; ++line) {
            const auto outer = line / stride;
            const auto inner = line % stride;
            for (std::size_t m = 0; m < M; ++m) {
                std::vector<ScalarDataPoint> knots;
                knots.reserve(n);
                for (std::size_t i = 0; i < n; ++i)
                    knots.emplace_back(axis[i], values[(outer * n + i) * stride + inner][m]);
                RAMDataSet<> slice(std::move(knots));
                CubicSplines<> fit(slice, boundaries);
                for (std::size_t i = 0; i < n - 1; ++i)
                    for (std::size_t k = 0; k < 4; ++k)
                        next[(outer * width + 4*i + k) * stride + inner][m] = fit.polynomials[i].data()[k];
            }
        }
        stride *= width;
        values.swap(next);
    }
    axes.swap(nextAxes);
    coefficients.swap(values);
}

template<std::size_t N, std::size_t M>
DataPoint<N, M> CubicSplines<N, M>::compute(typename DataPoint<N, M>::Input x) {
    const auto query = tensor_interpolation::coordinates<N>(x);
    std::array<std::size_t, N> start;
    std::array<double, N> offset;
    for (std::size_t d = 0; d < N; ++d) {
        const auto& axis = axes[d];
        if (!(query[d] >= axis.front() && query[d] <= axis.back()))
            throw std::out_of_range("Query outside spline grid");
        const auto upper = std::upper_bound(axis.begin(), axis.end() - 1, query[d]);
        const auto interval = static_cast<std::size_t>(upper - axis.begin() - 1);
        start[d] = 4 * interval;
        offset[d] = query[d] - axis[interval];
    }
    // Nested Horner evaluation visits only the powers of the selected cell.
    auto evaluate = [&](auto& self, std::size_t d, std::size_t index) -> std::array<double, M> {
        if (d == N) return coefficients[index];
        const auto first = index * (4 * (axes[d].size() - 1)) + start[d];
        auto result = self(self, d + 1, first + 3);
        for (int k = 2; k >= 0; --k) {
            const auto term = self(self, d + 1, first + k);
            for (std::size_t m = 0; m < M; ++m) result[m] = result[m] * offset[d] + term[m];
        }
        return result;
    };
    const auto values = evaluate(evaluate, 0, 0);
    typename DataPoint<N, M>::Fields fields;
    std::copy(query.begin(), query.end(), fields.begin());
    std::copy(values.begin(), values.end(), fields.begin() + N);
    return DataPoint<N, M>(fields);
}

template<std::size_t N, std::size_t M>
void CubicSplines<N, M>::write_coefficients(std::ostream& out) const {
    for (std::size_t d = 0; d < N; ++d) {
        if (d) out << ',';
        out << "left" << d << ",right" << d << ",power" << d;
    }
    for (std::size_t m = 0; m < M; ++m) out << ",coefficient" << m;
    out << '\n';
    for (std::size_t i = 0; i < coefficients.size(); ++i) {
        auto index = i;
        std::array<std::size_t, N> terms;
        for (std::size_t d = N; d-- > 0;) {
            const auto width = 4 * (axes[d].size() - 1);
            terms[d] = index % width;
            index /= width;
        }
        for (std::size_t d = 0; d < N; ++d) {
            if (d) out << ',';
            const auto cell = terms[d] / 4;
            out << axes[d][cell] << ',' << axes[d][cell+1] << ',' << terms[d] % 4;
        }
        for (double coefficient : coefficients[i]) out << ',' << coefficient;
        out << '\n';
    }
}

#endif
