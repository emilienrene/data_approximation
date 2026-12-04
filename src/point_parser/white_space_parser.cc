#include "white_space_parser.hh"

WhiteSpaceParser::WhiteSpaceParser(std::istream& input)
    : TextPointParser(input, Separator::whitespace) {}
