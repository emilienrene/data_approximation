/// @file include/point_parser/c_s_v_parser.hh
#ifndef CSVPARSERHEADERDEF
#define CSVPARSERHEADERDEF
/* -------------------------------------------------------------------------- */
#include "point_parser/point_parser.hh"

/**
 * Read one comma-separated pair of numeric coordinates per nonblank line.
 */
class CSVParser : public PointParser
{

    /* ------------------------------------------------------------------------ */
    /* Methods                                                                  */
    /* ------------------------------------------------------------------------ */

public:
    //! Start reading points from the supplied stream.
    /// @param input Stream supplying the sample records. It must outlive reads from it.
    explicit CSVParser(std::istream& input);
    /// @copydoc PointParser::readNext
    std::optional<DataPoint> readNext() override;
};

/* -------------------------------------------------------------------------- */
#endif // CSVPARSERHEADERDEF
