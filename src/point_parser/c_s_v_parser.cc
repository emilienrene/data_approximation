/// @file src/point_parser/c_s_v_parser.cc
/* -------------------------------------------------------------------------- */
#include "point_parser/c_s_v_parser.hh"

/* -------------------------------------------------------------------------- */

CSVParser::CSVParser(std::istream& input)
    : PointParser(input) {}

/* -------------------------------------------------------------------------- */

std::optional<DataPoint> CSVParser::readNext() {
    return read_text_point(Separator::comma);
}

/* -------------------------------------------------------------------------- */
