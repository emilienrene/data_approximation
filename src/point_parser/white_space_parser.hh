#pragma once
#include "text_point_parser.hh"

class WhiteSpaceParser : public TextPointParser {
public:
    explicit WhiteSpaceParser(std::istream& input);
};
