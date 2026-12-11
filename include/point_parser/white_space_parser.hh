/// @file include/point_parser/white_space_parser.hh
#ifndef WHITESPACEPARSERHEADERDEF
#define WHITESPACEPARSERHEADERDEF
/* -------------------------------------------------------------------------- */
#include "point_parser/point_parser.hh"

/**
 * Read one whitespace-separated pair of numeric coordinates per nonblank line.
 */
class WhiteSpaceParser : public PointParser
{

    /* ------------------------------------------------------------------------ */
    /* Methods                                                                  */
    /* ------------------------------------------------------------------------ */

public:
    //! Start reading points from the supplied stream.
    /// @param input Stream supplying the sample records. It must outlive reads from it.
    explicit WhiteSpaceParser(std::istream& input);
    /// @copydoc PointParser::readNext
    std::optional<DataPoint> readNext() override;
};

/* -------------------------------------------------------------------------- */
#endif // WHITESPACEPARSERHEADERDEF
