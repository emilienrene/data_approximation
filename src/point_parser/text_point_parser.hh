#ifndef TEXTPOINTPARSERHEADERDEF
#define TEXTPOINTPARSERHEADERDEF

#include "point_parser.hh"
#include <cstddef>

/**
 * Read nonblank lines using the delimiter selected by the concrete parser.
 * @tparam Record Concrete contiguous record type to fill on each successful read.
 */
template <class Record>
class TextPointParser : public PointParser<Record> {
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

private:
    std::istream* source;
    Separator separator;
    std::size_t line{};
};

#include "text_point_parser.cc"

#endif // TEXTPOINTPARSERHEADERDEF
