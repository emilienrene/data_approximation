#ifndef WHITESPACEPARSERIMPLEMENTATIONDEF
#define WHITESPACEPARSERIMPLEMENTATIONDEF

#include "white_space_parser.hh"

template <class Record>
WhiteSpaceParser<Record>::WhiteSpaceParser(std::istream& input)
    : TextPointParser<Record>(input, TextPointParser<Record>::Separator::whitespace) {}

#endif // WHITESPACEPARSERIMPLEMENTATIONDEF
