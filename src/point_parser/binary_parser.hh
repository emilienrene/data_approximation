#ifndef BINARYPARSERHEADERDEF
#define BINARYPARSERHEADERDEF
#include "point_parser.hh"
#include <cstddef>
#include <filesystem>
#include <fstream>
#include <stdexcept>
#include <type_traits>

/**
 * Parse sequential (x, y) samples and read fixed-size binary records by index.
 */
class BinaryParser : public PointParser {
public:

    /* ------------------------------------------------------------------------ */
    /* Constructors/Destructors                                                 */
    /* ------------------------------------------------------------------------ */

    //! Start reading points from the supplied stream.
    explicit BinaryParser(std::istream& input);

    //! Own a seekable file of fixed-size records (sample pairs by default).
    explicit BinaryParser(const std::filesystem::path& path, std::size_t recordBytes = sizeof(DataPoint));

    /* ------------------------------------------------------------------------ */
    /* Methods                                                                  */
    /* ------------------------------------------------------------------------ */

    //! Read the next point or return an empty optional at end of input.
    std::optional<DataPoint> readNext() override;

    //! Release the owned file, if any, and restart on a borrowed sample stream.
    void begin(std::istream& input) override;
    /// Return the number of fixed-width records in the backing file.
    std::size_t record_count() const;

    //! Read from the owned file without advancing sequential sample traversal.
    template<class Record>
    void read_records(std::size_t first, std::size_t count, Record* dest) const;
private:
    void read_record_bytes(std::size_t first, std::size_t count, std::size_t elementBytes, char* dest) const;
    mutable std::ifstream input;
    std::size_t recordBytes{};
    std::size_t records{};
    std::size_t nextSample{};
};

#include "binary_parser_templates.cc"

#endif // BINARYPARSERHEADERDEF
