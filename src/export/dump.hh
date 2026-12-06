#ifndef DUMPHEADERDEF
#define DUMPHEADERDEF
#include "export.hh"
#include <iosfwd>

/// Export sampled values or fitted coefficients as buffered CSV.
class Dump : public Export {
public:
    /// Write the coefficient table using the schema of the fitted method.
    static void write_coefficients(const Interpolator& fit, std::ostream& output);
    using Export::Export;
    void write(std::ostream& output) const override;
};

#endif // DUMPHEADERDEF
