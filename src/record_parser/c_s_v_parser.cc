#ifndef CSVPARSERIMPLEMENTATIONDEF
#define CSVPARSERIMPLEMENTATIONDEF

#include "record_parser/c_s_v_parser.hh"

template <class Record>
CSVParser<Record>::CSVParser(std::istream &input)
    : TextPointParser<Record>(input, TextPointParser<Record>::Separator::comma) {}

template <class Record>
CSVParser<Record>::CSVParser(const std::filesystem::path& path)
    : TextPointParser<Record>(path, TextPointParser<Record>::Separator::comma) {}

template <class Record>
void CSVParser<Record>::write_records(std::ostream& output, const Record* records, std::size_t count) {
    TextPointParser<Record>::write_block(output, records, count, ',');
}

#endif // CSVPARSERIMPLEMENTATIONDEF
