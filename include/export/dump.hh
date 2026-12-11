/// @file include/export/dump.hh
#ifndef DUMPHEADERDEF
#define DUMPHEADERDEF
/* -------------------------------------------------------------------------- */
#include "export/export.hh"
#include <iosfwd>

/// Export sampled values or fitted coefficients as buffered CSV.
class Dump : public Export
{

    /* ------------------------------------------------------------------------ */
    /* Methods                                                                  */
    /* ------------------------------------------------------------------------ */

public:
    /// Write the coefficient table using the schema of the fitted method.
    /// @param fit Fitted interpolator supplying the coefficient table.
    /// @param[out] output Destination stream for coefficient CSV.
    static void write_coefficients(const Interpolator& fit, std::ostream& output);
    using Export::Export;
    /// Write sampled x and y values as buffered CSV.
    /// @param[out] output Destination for the generated CSV.
    void write(std::ostream& output) const override;
};

/* -------------------------------------------------------------------------- */
#endif // DUMPHEADERDEF
