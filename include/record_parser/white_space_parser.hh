/// @file record_parser/white_space_parser.hh
#ifndef WHITESPACEPARSERHEADERDEF
#define WHITESPACEPARSERHEADERDEF
#include "record_parser/text_point_parser.hh"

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
    /// Open and index a stable text file for block reads.
    /// @param path File containing one record per nonblank line.
    explicit WhiteSpaceParser(const std::filesystem::path& path);

    /// Encode consecutive records in this parser's text format.
    /// @param output Destination stream.
    /// @param records Start of the record array.
    /// @param count Number of records to encode.
    static void write_records(std::ostream& output, const Record* records, std::size_t count);
};

#include "record_parser/white_space_parser.cc"

#endif // WHITESPACEPARSERHEADERDEF
