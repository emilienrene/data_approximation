#ifndef WHITESPACEPARSERIMPLEMENTATIONDEF
#define WHITESPACEPARSERIMPLEMENTATIONDEF

#include "record_parser/white_space_parser.hh"

template <class Record>
WhiteSpaceParser<Record>::WhiteSpaceParser(std::istream& input)
    : TextPointParser<Record>(input, TextPointParser<Record>::Separator::whitespace) {}

template <class Record>
WhiteSpaceParser<Record>::WhiteSpaceParser(const std::filesystem::path& path)
    : TextPointParser<Record>(path, TextPointParser<Record>::Separator::whitespace) {}

template <class Record>
void WhiteSpaceParser<Record>::write_records(std::ostream& output, const Record* records, std::size_t count) {
    TextPointParser<Record>::write_block(output, records, count, ' ');
}

#endif // WHITESPACEPARSERIMPLEMENTATIONDEF
