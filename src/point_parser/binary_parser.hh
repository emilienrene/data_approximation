#pragma once
#include "point_parser.hh"

// Each headerless record is a pair of native doubles in x, y order.
class BinaryParser : public PointParser {
public:
    explicit BinaryParser(std::istream& input) : source(&input) {}
    void begin(std::istream& input) override { source = &input; }
    std::optional<DataPoint> readNext() override;
private:
    std::istream* source;
};
