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
    void encode(std::ostream& output, const Record* records, std::size_t count) const override;
    std::optional<Record> decode(std::istream& input, std::size_t& lineNumber) const;
    static constexpr std::size_t stride = 1024;
    std::ifstream owned;
    mutable std::ifstream indexed;
    std::vector<std::pair<std::streampos, std::size_t>> checkpoints;
    std::size_t records{};
    std::istream* source;
    Separator separator;
    std::size_t line{};
};

#include "record_parser/text_point_parser.cc"

#endif // TEXTPOINTPARSERHEADERDEF
