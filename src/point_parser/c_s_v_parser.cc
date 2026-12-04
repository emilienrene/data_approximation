#include "c_s_v_parser.hh"

CSVParser::CSVParser(std::istream& input)
    : TextPointParser(input, Separator::comma) {}
