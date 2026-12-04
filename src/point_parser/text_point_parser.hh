#pragma once

#include "point_parser.hh"
#include <cstddef>

// Both text formats contain one x,y pair per nonblank line.
class TextPointParser : public PointParser {
public:
    void begin(std::istream& input) override;
    std::optional<DataPoint> readNext() override;
protected:
    enum class Separator { comma, whitespace };
    TextPointParser(std::istream& input, Separator separator);
private:
    std::istream* source;
    Separator separator;
    std::size_t line{};
};
