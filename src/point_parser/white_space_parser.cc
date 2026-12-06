#include "white_space_parser.hh"

WhiteSpaceParser::WhiteSpaceParser(std::istream& input)
    : PointParser(input) {}

std::optional<DataPoint> WhiteSpaceParser::readNext() {
    return read_text_point(Separator::whitespace);
}
