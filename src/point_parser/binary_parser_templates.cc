/// @file src/point_parser/binary_parser_templates.cc
#ifndef BINARYRECORDTEMPLATESDEF
#define BINARYRECORDTEMPLATESDEF
/* -------------------------------------------------------------------------- */
#include "point_parser/binary_parser.hh"

template<class Record>

/* -------------------------------------------------------------------------- */

void BinaryParser::read_records(std::size_t first, std::size_t count, Record* dest) const {
    static_assert(std::is_trivially_copyable_v<Record>);
    if constexpr (std::is_same_v<Record, DataPoint>) {
        read_points(first, count, dest);
    } else {
        read_record_bytes(first, count, sizeof(Record), reinterpret_cast<char*>(dest));
    }
}

#endif // BINARYRECORDTEMPLATESDEF

/* -------------------------------------------------------------------------- */
