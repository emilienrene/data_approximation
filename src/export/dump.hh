#ifndef DUMPHEADERDEF
#define DUMPHEADERDEF
#include "export.hh"
#include <iosfwd>

/// Export sampled values as buffered CSV.
class Dump : public Export {
public:
    using Export::Export;
    void write(std::ostream& output) const override;
};

#endif // DUMPHEADERDEF
