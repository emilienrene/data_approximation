#ifndef WHITESPACEPARSERHEADERDEF
#define WHITESPACEPARSERHEADERDEF
#include "text_point_parser.hh"

/**
 * Read one whitespace-separated numeric record per nonblank line.
 * @tparam Record Concrete contiguous record type to fill on each successful read.
 */
template <class Record>
class WhiteSpaceParser : public TextPointParser<Record> {
public:

    /* ------------------------------------------------------------------------ */
    /* Constructors/Destructors                                                 */
    /* ------------------------------------------------------------------------ */

    /**
     * Borrow the input stream and select whitespace separation.
     *
     * @param input Stream supplying the sample records. It must outlive reads from it.
     */
    explicit WhiteSpaceParser(std::istream& input);
};

#include "white_space_parser.cc"

#endif // WHITESPACEPARSERHEADERDEF
