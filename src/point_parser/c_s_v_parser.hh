#ifndef CSVPARSERHEADERDEF
#define CSVPARSERHEADERDEF
#include "point_parser.hh"

/**
 * Read one comma-separated pair of numeric coordinates per nonblank line.
 */
class CSVParser : public PointParser {
public:

    /* ------------------------------------------------------------------------ */
    /* Constructors/Destructors                                                 */
    /* ------------------------------------------------------------------------ */

    //! Start reading points from the supplied stream.
    explicit CSVParser(std::istream& input);
    std::optional<DataPoint> readNext() override;
};

#endif // CSVPARSERHEADERDEF
