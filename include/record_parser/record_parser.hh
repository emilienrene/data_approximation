/// @file record_parser/record_parser.hh
#ifndef RECORDPARSERHEADERDEF
#define RECORDPARSERHEADERDEF

#include "types/data_point.hh"
#include <istream>
#include <optional>
#include <vector>

/**
 * Read typed records from an input source.
 * @tparam Record Value returned by a successful sequential read.
 */
template <class Record>
class RecordParser
{
public:
    /* ------------------------------------------------------------------------ */
    /* Constructors/Destructors                                                 */
    /* ------------------------------------------------------------------------ */

    //! Destroy the RecordParser object.
    virtual ~RecordParser();

    /* ------------------------------------------------------------------------ */
    /* Methods                                                                  */
    /* ------------------------------------------------------------------------ */

    /**
     * Borrow the stream starting at its current position.
     *
     * @param input Stream to borrow starting at its current read position.
     */
    virtual void begin(std::istream &input) = 0;
    /**
     * Consume the next complete record from the current input.
     *
     * @return The parsed record, or std::nullopt at clean end of input.
     */
    virtual std::optional<Record> readNext() = 0;

    /// @return Number of records in an owned, indexed file.
    virtual std::size_t record_count() const = 0;
    /// Position the next sequential read at index (record_count() denotes EOF).
    /// @param index Zero-based position in the owned file.
    virtual void seek_records(std::size_t index) = 0;
    /// Copy count records starting at first into dest, preserving the sequential cursor.
    /// Indexed operations require a file-backed parser.
    virtual void read_records(std::size_t first, std::size_t count, Record* dest) const = 0;

    /// Consume up to count consecutive records using this parser's native format.
    /// @param count Maximum records to consume. Zero leaves the input untouched.
    /// @return Decoded records in input order. A short batch indicates clean EOF.
    std::vector<Record> read_records(std::size_t count);
    /// Encode count records to output in this parser's native format.
    /// @param output Destination stream.
    /// @param records First record in the source array.
    /// @param count Number of records to write.
    void write_records(std::ostream& output, const Record* records, std::size_t count) const;

private:
    /// Encode records using this parser's native format.
    /// @param output Destination stream.
    /// @param records First record in the input array.
    /// @param count Number of records to encode.
    virtual void encode(std::ostream& output, const Record* records, std::size_t count) const = 0;
};

#include "record_parser/record_parser.cc"

#endif // RECORDPARSERHEADERDEF
