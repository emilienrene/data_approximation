#ifndef CSVPARSERHEADERDEF
#define CSVPARSERHEADERDEF
#include "text_point_parser.hh"

/**
 * Read one comma-separated numeric record per nonblank line.
 * @tparam Record Concrete contiguous record type to fill on each successful read.
 */
template <class Record>
class CSVParser : public TextPointParser<Record>
{
public:
    /* ------------------------------------------------------------------------ */
    /* Constructors/Destructors                                                 */
    /* ------------------------------------------------------------------------ */

    /**
     * Borrow the input stream and select comma separation.
     *
     * @param input Stream supplying the sample records. It must outlive reads from it.
     */
    explicit CSVParser(std::istream &input);
};

#include "c_s_v_parser.cc"

#endif // CSVPARSERHEADERDEF
