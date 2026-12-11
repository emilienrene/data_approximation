/// @file include/point_parser/point_parser.hh
#ifndef POINTPARSERHEADERDEF
#define POINTPARSERHEADERDEF

/* -------------------------------------------------------------------------- */
#include "types/data_point.hh"
#include <istream>
#include <optional>

/**
 * Read finite sample points from a borrowed input stream.
 */
class PointParser
{

    /* ------------------------------------------------------------------------ */
    /* Methods                                                                  */
    /* ------------------------------------------------------------------------ */

public:
    //! Destroy the PointParser object.
    virtual ~PointParser();
    //! Borrow the stream starting at its current position.
    /// @param input Stream to borrow starting at its current read position.
    virtual void begin(std::istream& input);
    //! Return one finite sample, or nullopt at a clean end of input.
    /// @return The next finite sample, or std::nullopt at clean end of input.
    virtual std::optional<DataPoint> readNext() = 0;

    /* ------------------------------------------------------------------------ */
    /* Methods                                                                  */
    /* ------------------------------------------------------------------------ */

protected:
    PointParser();
    /// Borrow an input stream at its current position.
    explicit PointParser(std::istream& input);
    /// Delimiter between the two coordinates in a text record.
    enum class Separator { comma, whitespace };
    /// Parse the next text point using the chosen delimiter.
    std::optional<DataPoint> read_text_point(Separator separator);
    /// Borrowed stream supplying the next record.
    std::istream* source{};

    /* ------------------------------------------------------------------------ */
    /* Members                                                                  */
    /* ------------------------------------------------------------------------ */

private:
    std::size_t line{};
};

/* -------------------------------------------------------------------------- */
#endif // POINTPARSERHEADERDEF
