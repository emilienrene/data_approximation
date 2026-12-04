#include "text_point_parser.hh"
#include <cctype>
#include <cmath>
#include <sstream>
#include <stdexcept>
#include <string>

TextPointParser::TextPointParser(std::istream& input, Separator separator)
    : source(&input), separator(separator) {}

void TextPointParser::begin(std::istream& input) {
    source = &input;
    line = 0;
}

std::optional<DataPoint> TextPointParser::readNext() {
    std::string row;
    while (std::getline(*source, row)) {
        ++line;
        std::istringstream fields(row);
        fields >> std::ws;
        if (fields.eof()) continue;

        DataPoint point{};
        if (fields >> point.x) {
            bool separated;
            if (separator == Separator::comma) {
                fields >> std::ws;
                separated = fields.get() == ',';
            } else {
                separated = std::isspace(fields.peek()) != 0;
            }
            if (separated && fields >> point.y && (fields >> std::ws).eof() &&
                std::isfinite(point.x) && std::isfinite(point.y))
                return point;
        }
        throw std::runtime_error("Invalid point on line " + std::to_string(line));
    }
    if (source->bad() || !source->eof()) throw std::runtime_error("Error reading input stream");
    return std::nullopt;
}
