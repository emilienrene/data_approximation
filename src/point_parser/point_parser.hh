#ifndef POINTPARSERHEADERDEF
#define POINTPARSERHEADERDEF

#include "../types/data_point.hh"
#include <istream>
#include <optional>

/**
 * Read typed records from an input source.
 * @tparam Record Value returned by a successful sequential read.
 */
template <class Record>
class PointParser
{
public:
    /* ------------------------------------------------------------------------ */
    /* Constructors/Destructors                                                 */
    /* ------------------------------------------------------------------------ */

    //! Destroy the PointParser object.
    virtual ~PointParser();

    /* ------------------------------------------------------------------------ */
    /* Methods                                                                  */
    /* ------------------------------------------------------------------------ */

    /**
     * Borrow the stream starting at its current position.
     *
     * @param input Stream to borrow starting at its current read position.
     */
    virtual void begin(std::istream &input) = 0;
    /**
     * Consume the next complete record from the current input.
     *
     * @return The parsed record, or std::nullopt at clean end of input.
     */
    virtual std::optional<Record> readNext() = 0;
};

#include "point_parser.cc"

#endif // POINTPARSERHEADERDEF
