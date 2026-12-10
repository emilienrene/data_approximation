#ifndef CSVPARSERIMPLEMENTATIONDEF
#define CSVPARSERIMPLEMENTATIONDEF

#include "c_s_v_parser.hh"

template <class Record>
CSVParser<Record>::CSVParser(std::istream &input)
    : TextPointParser<Record>(input, TextPointParser<Record>::Separator::comma) {}

#endif // CSVPARSERIMPLEMENTATIONDEF
