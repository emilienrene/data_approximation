#pragma once
#include "text_point_parser.hh"

class CSVParser : public TextPointParser {
public:
    explicit CSVParser(std::istream& input);
};
