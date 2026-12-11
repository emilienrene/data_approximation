/// @file src/interpolator/barycentric.cc
/* -------------------------------------------------------------------------- */
#include <ostream>
#include "interpolator/barycentric.hh"

/* -------------------------------------------------------------------------- */

static std::vector<double> sample_values(const DataSet& data) {
    std::vector<double> values(data.size());
    for (std::size_t i = 0; i < values.size(); ++i)
        values[i] = data.get_point(i).y();
    return values;
}

/* -------------------------------------------------------------------------- */

Barycentric::Barycentric(RAMDataSet& data)
    : dataSet(data), basis(data), coefficients(sample_values(data)) {}

/* -------------------------------------------------------------------------- */

void Barycentric::compute_coefficients() {
    auto values = sample_values(dataSet);
    basis.compute_weights();
    coefficients.swap(values);
}

/* -------------------------------------------------------------------------- */

DataPoint Barycentric::compute(double x) {
    const auto values = basis.evaluate_basis(x);
    long double y = 0;
    for (std::size_t i = 0; i < coefficients.size(); ++i)
        y += static_cast<long double>(coefficients[i]) * values[i];
    return {x, static_cast<double>(y)};
}

/* -------------------------------------------------------------------------- */

void Barycentric::write_coefficients(std::ostream& output) const {
    output << "x,coefficient,weight_sign,log_abs_weight\n";
    for (std::size_t i = 0; i < coefficients.size(); ++i)
        output << dataSet.get_point(i).x() << ',' << coefficients[i] << ','
               << (i % 2 ? -1 : 1) << ',' << basis.log_weight(i) << '\n';
}

/* -------------------------------------------------------------------------- */
