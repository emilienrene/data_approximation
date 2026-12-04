#include "binary_parser.hh"
#include <cmath>
#include <stdexcept>

std::optional<DataPoint> BinaryParser::readNext() {
    double values[2];
    if (source->read(reinterpret_cast<char*>(values), sizeof(values))) {
        if (!std::isfinite(values[0]) || !std::isfinite(values[1]))
            throw std::invalid_argument("Non-finite binary sample");
        return DataPoint{values[0], values[1]};
    }
    if (!source->bad() && source->eof() && source->gcount() == 0) return std::nullopt;
    throw std::runtime_error("Incomplete or unreadable binary point");
}
