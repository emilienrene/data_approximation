#ifndef WHITESPACEPARSERHEADERDEF
#define WHITESPACEPARSERHEADERDEF
#include "point_parser.hh"

/**
 * Read one whitespace-separated pair of numeric coordinates per nonblank line.
 */
class WhiteSpaceParser : public PointParser {
public:

    /* ------------------------------------------------------------------------ */
    /* Constructors/Destructors                                                 */
    /* ------------------------------------------------------------------------ */

    //! Start reading points from the supplied stream.
    explicit WhiteSpaceParser(std::istream& input);
    std::optional<DataPoint> readNext() override;
};

#endif // WHITESPACEPARSERHEADERDEF
