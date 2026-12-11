#ifndef RECORDPARSERIMPLEMENTATIONDEF
#define RECORDPARSERIMPLEMENTATIONDEF

#include "record_parser/record_parser.hh"

template <class Record>
RecordParser<Record>::~RecordParser() = default;

template <class Record>
std::vector<Record> RecordParser<Record>::read_records(std::size_t count) {
    std::vector<Record> result;
    while (result.size() < count) {
        auto record = readNext();
        if (!record) break;
        result.push_back(*record);
    }
    return result;
}

template <class Record>
void RecordParser<Record>::write_records(std::ostream& output, const Record* records, std::size_t count) const {
    encode(output, records, count);
}

#endif // RECORDPARSERIMPLEMENTATIONDEF
