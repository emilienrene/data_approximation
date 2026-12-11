/// @file src/point_parser/white_space_parser.cc
/* -------------------------------------------------------------------------- */
#include "point_parser/white_space_parser.hh"

/* -------------------------------------------------------------------------- */

WhiteSpaceParser::WhiteSpaceParser(std::istream& input)
    : PointParser(input) {}

/* -------------------------------------------------------------------------- */

std::optional<DataPoint> WhiteSpaceParser::readNext() {
    return read_text_point(Separator::whitespace);
}

/* -------------------------------------------------------------------------- */
