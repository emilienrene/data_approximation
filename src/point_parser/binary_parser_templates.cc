#ifndef BINARYRECORDTEMPLATESDEF
#define BINARYRECORDTEMPLATESDEF
#include "binary_parser.hh"

template<class Record>
void BinaryParser::read_records(std::size_t first, std::size_t count, Record* dest) const {
    static_assert(std::is_trivially_copyable_v<Record>);
    read_record_bytes(first, count, sizeof(Record), reinterpret_cast<char*>(dest));
}

#endif // BINARYRECORDTEMPLATESDEF
