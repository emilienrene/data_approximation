/// @file src/export/dump.cc
/* -------------------------------------------------------------------------- */
#include "export/dump.hh"
#include <limits>
#include <ostream>
#include <sstream>
#include <stdexcept>

/* -------------------------------------------------------------------------- */

void Dump::write(std::ostream& output) const {
    constexpr std::size_t batchSize = 1024;
    output.precision(std::numeric_limits<double>::max_digits10);
    std::ostringstream batch;
    batch.imbue(output.getloc());
    batch.flags(output.flags() & ~std::ios::unitbuf);
    batch.precision(output.precision());
    batch.fill(output.fill());
    batch.width(output.width(0));
    std::size_t rows = 0;

    auto write_batch = [&] {
        const std::string bytes = batch.str();
        if (!output.write(bytes.data(), static_cast<std::streamsize>(bytes.size())))
            throw std::runtime_error("Could not write interpolated points");
        batch.str({});
        rows = 0;
    };

    for_each_sample([&](DataPoint point) {
        if (!(batch << point.x() << ',' << point.y() << '\n'))
            throw std::runtime_error("Could not format interpolated point");
        if (++rows == batchSize) write_batch();
    });
    if (rows) write_batch();
    if (!output.flush()) throw std::runtime_error("Could not flush interpolated points");
}

/* -------------------------------------------------------------------------- */

void Dump::write_coefficients(const Interpolator& fit, std::ostream& output) {
    output.precision(std::numeric_limits<long double>::max_digits10);
    fit.write_coefficients(output);
    if (!output.flush()) throw std::runtime_error("Could not write fitted coefficients");
}

/* -------------------------------------------------------------------------- */
