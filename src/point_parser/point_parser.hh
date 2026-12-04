#pragma once

#include "../types/data_point.hh"
#include <istream>
#include <optional>

class PointParser {
public:
    virtual ~PointParser() = default;
    // Borrow the stream starting at its current position.
    virtual void begin(std::istream& input) = 0;
    // Return one finite sample, or nullopt at a clean end of input.
    virtual std::optional<DataPoint> readNext() = 0;
};
