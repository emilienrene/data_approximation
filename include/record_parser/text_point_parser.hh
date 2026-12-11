/// @file record_parser/text_point_parser.hh
#ifndef TEXTPOINTPARSERHEADERDEF
#define TEXTPOINTPARSERHEADERDEF

#include "record_parser/record_parser.hh"
#include <cstddef>
#include <filesystem>
#include <fstream>
#include <utility>

/**
 * Read nonblank lines using the delimiter selected by the concrete parser.
 * @tparam Record Concrete contiguous record type to fill on each successful read.
 */
template <class Record>
class TextPointParser : public RecordParser<Record> {
public:
    /**
     * Borrow a new stream and restart line numbering.
     *
     * @param input Borrowed stream that must remain valid during reads.
     */
    void begin(std::istream& input) override;

    /**
     * Consume one nonblank line and validate its delimiter, field count and finite values.
     * @return The parsed record, or std::nullopt at a clean end of input.
     * @throws std::runtime_error If a line is malformed or the input cannot be read.
     */
    std::optional<Record> readNext() override;

    using RecordParser<Record>::read_records;

    /// @return Number of nonblank records in the owned file.
    /// @throws std::logic_error For a borrowed sequential stream.
    std::size_t record_count() const override;
    /// @copydoc RecordParser::seek_records
    void seek_records(std::size_t index) override;

    /// Read a file block without disturbing sequential traversal.
    /// @param first Zero-based record index.
    /// @param count Number of records to decode.
    /// @param dest Storage for count records.
    /// @throws std::out_of_range If the range exceeds the file.
    void read_records(std::size_t first, std::size_t count, Record* dest) const override;

protected:
    /// Delimiter between consecutive fields in a text record.
    enum class Separator { comma, whitespace };

    /**
     * Start parsing text from the supplied stream.
     *
     * @param input Borrowed stream that must remain valid during reads.
     * @param separator Delimiter used to parse each nonblank line.
     */
    TextPointParser(std::istream& input, Separator separator);

    /// Open a text file and index its records using the supplied delimiter.
    TextPointParser(const std::filesystem::path& path, Separator separator);
    /// Write a batch of records using the supplied field delimiter.
    static void write_block(std::ostream& output, const Record* records, std::size_t count, char delimiter);

private:
    /// Encode records using this parser's native format.
    /// @param output Destination stream.
    /// @param records First record in the input array.
    /// @param count Number of records to encode.
    void encode(std::ostream& output, const Record* records, std::size_t count) const override;
    /// Decode the next nonblank line and validate its record.
    /// @param input Source text stream.
    /// @param lineNumber Physical line counter updated while reading.
    /// @return Decoded record, or no value at clean end of input.
    std::optional<Record> decode(std::istream& input, std::size_t& lineNumber) const;
    /// Number of records between stored text-file checkpoints.
    static constexpr std::size_t stride = 1024;
    /// Owned stream used for sequential reads from a file.
    std::ifstream owned;
    /// Independent stream used for indexed reads without moving the sequential cursor.
    mutable std::ifstream indexed;
    /// File positions and physical line numbers for sparse record indexing.
    std::vector<std::pair<std::streampos, std::size_t>> checkpoints;
    /// Total indexed record count in the owned file.
    std::size_t records{};
    /// Borrowed pointer to the active sequential input stream.
    std::istream* source;
    /// Delimiter mode used to decode and encode text records.
    Separator separator;
    /// Physical line number reached by sequential parsing.
    std::size_t line{};
};

#include "record_parser/text_point_parser.cc"

#endif // TEXTPOINTPARSERHEADERDEF
