#ifndef POINTPARSERHEADERDEF
#define POINTPARSERHEADERDEF

#include "../types/data_point.hh"
#include <istream>
#include <optional>

/**
 * Read finite sample points from a borrowed input stream.
 */
class PointParser {
public:

    /* ------------------------------------------------------------------------ */
    /* Constructors/Destructors                                                 */
    /* ------------------------------------------------------------------------ */

    //! Destroy the PointParser object.
    virtual ~PointParser() = default;

    /* ------------------------------------------------------------------------ */
    /* Methods                                                                  */
    /* ------------------------------------------------------------------------ */

    //! Borrow the stream starting at its current position.
    virtual void begin(std::istream& input) {
        source = &input;
        line = 0;
    }
    //! Return one finite sample, or nullopt at a clean end of input.
    virtual std::optional<DataPoint> readNext() = 0;

protected:
    PointParser() = default;
    /// Borrow an input stream at its current position.
    explicit PointParser(std::istream& input) : source(&input) {}
    /// Delimiter between the two coordinates in a text record.
    enum class Separator { comma, whitespace };
    /// Parse the next text point using the chosen delimiter.
    std::optional<DataPoint> read_text_point(Separator separator);
    /// Borrowed stream supplying the next record.
    std::istream* source{};

private:
    std::size_t line{};
};

#endif // POINTPARSERHEADERDEF
