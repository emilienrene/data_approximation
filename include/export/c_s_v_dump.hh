/// @file include/export/c_s_v_dump.hh
#ifndef CSVDUMPHEADERDEF
#define CSVDUMPHEADERDEF
/* -------------------------------------------------------------------------- */
#include "export/dump.hh"
#include <string>

/// Export sampled points as CSV through either a stream or a destination file.
class CSVDump : public Dump
{

    /* ------------------------------------------------------------------------ */
    /* Methods                                                                  */
    /* ------------------------------------------------------------------------ */

public:
    /// @copydoc Export::Export
    using Dump::Dump;
    /// @copydoc Dump::write
    void write(std::ostream& output) const override;
    /// Write an x,y header and samples, overwriting the destination file.
    /// @param filePath Destination path; parent directories must already exist.
    /// @throws std::runtime_error If the file cannot be opened or completely written.
    void write(const std::string& filePath) const;
};
/* -------------------------------------------------------------------------- */
#endif // CSVDUMPHEADERDEF
