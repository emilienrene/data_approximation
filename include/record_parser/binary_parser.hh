/// @file record_parser/binary_parser.hh
#ifndef BINARYPARSERHEADERDEF
#define BINARYPARSERHEADERDEF
#include "record_parser/record_parser.hh"
#include <cstddef>
#include <filesystem>
#include <fstream>
#include <stdexcept>
#include <type_traits>

/**
 * Read fixed-width binary records sequentially or by index in an owned file.
 * @tparam Record ScalarDataPoint, SplinePolynomial, or an internal Thomas equation row.
 */
template <class Record>
class BinaryParser : public RecordParser<Record>
{
public:
    using RecordParser<Record>::read_records;

    /* ------------------------------------------------------------------------ */
    /* Constructors/Destructors                                                 */
    /* ------------------------------------------------------------------------ */

    /**
     * Start reading records at the current position of a borrowed stream.
     *
     * @param input Stream supplying the sample records. It must outlive reads from it.
     */
    explicit BinaryParser(std::istream &input);

    /**
     * Open an owned file and calculate its record count from its byte length.
     *
     * @throws std::runtime_error If the file cannot be opened or ends with a partial record.
     * @throws std::invalid_argument If recordBytes is zero.
     * @param path File to open for indexed record reads.
     * @param recordBytes Positive byte width of one record. Defaults to its number of doubles times sizeof(double).
     */
    explicit BinaryParser(const std::filesystem::path &path, std::size_t recordBytes = Record::num_elements * sizeof(double));

    /* ------------------------------------------------------------------------ */
    /* Methods                                                                  */
    /* ------------------------------------------------------------------------ */

    /**
     * Read one record. An owned file uses the logical sequential index, while a
     * borrowed stream is consumed at its current byte position.
     * @return The decoded record, or std::nullopt at a clean end of input.
     * @throws std::runtime_error If the input is truncated or unreadable.
     * @throws std::invalid_argument If the decoded fields violate the record invariant.
     * @throws std::logic_error If the owned file uses a different record width.
     */
    std::optional<Record> readNext() override;

    /**
     * Release the owned file, if any, and restart on a borrowed sample stream.
     *
     * @param input Stream to borrow for subsequent sequential reads.
     */
    void begin(std::istream &input) override;
    /**
     * Return the number of fixed-width records in the backing file.
     *
     * @return Number of complete fixed-width records in the owned file.
     * @throws std::logic_error If the parser is borrowing a stream.
     */
    std::size_t record_count() const override;
    /// @copydoc RecordParser::seek_records
    void seek_records(std::size_t index) override;

    /**
     * Read from the owned file without advancing sequential sample traversal.
     *
     * Each record validates its decoded native doubles during construction.
     * @param first Zero-based index of the first record.
     * @param count Number of consecutive records to copy.
     * @param[out] dest Caller-provided storage for at least count records.
     *     If a read or validation fails, earlier records may already have been written.
     * @throws std::out_of_range If the requested block extends past the file.
     * @throws std::invalid_argument If the record width differs or a record is invalid.
     */
    void read_records(std::size_t first, std::size_t count, Record *dest) const override;

    /**
     * Write consecutive records in bounded batches of native doubles.
     * @param output Destination binary stream.
     * @param records First record, or null for an empty range.
     * @param count Number of records to encode.
     * @throws std::runtime_error If the write fails.
     */
    static void write_records(std::ostream& output, const Record* records, std::size_t count);

private:
    /// Encode records using this parser's native format.
    /// @param output Destination stream.
    /// @param records First record in the input array.
    /// @param count Number of records to encode.
    void encode(std::ostream& output, const Record* records, std::size_t count) const override;
    /**
     * Check the requested range and seek the owned input file to first * elementBytes.
     * An empty range is validated without moving the file position.
     * @param first Zero-based first record index.
     * @param count Number of records the caller intends to read.
     * @param elementBytes Expected width of one record in bytes.
     * @throws std::logic_error If there is no owned file.
     * @throws std::invalid_argument If the record widths differ.
     * @throws std::out_of_range If the range extends beyond the file.
     * @throws std::length_error If the offset or read size exceeds stream limits.
     * @throws std::runtime_error If the seek fails.
     */
    void seek_records(std::size_t first, std::size_t count, std::size_t elementBytes) const;
    /// Owned binary file stream used for sequential and indexed reads.
    mutable std::ifstream input;
    /// Borrowed pointer to the active sequential input stream.
    std::istream *source{};
    /// Encoded byte width of one native binary record.
    std::size_t recordBytes{};
    /// Total indexed record count in the owned file.
    std::size_t records{};
    /// Index of the next record consumed by sequential reads.
    std::size_t nextSample{};
};

#include "record_parser/binary_parser.cc"

#endif // BINARYPARSERHEADERDEF
