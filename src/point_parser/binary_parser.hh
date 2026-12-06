#ifndef BINARYPARSERHEADERDEF
#define BINARYPARSERHEADERDEF
#include "point_parser.hh"
#include <cstddef>
#include <filesystem>
#include <fstream>
#include <limits>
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
    explicit BinaryParser(std::istream& input) : PointParser(input) {}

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
    void read_records(std::size_t first, std::size_t count, Record* dest) const {
        static_assert(std::is_trivially_copyable_v<Record>);
        const auto length = record_count();
        if (sizeof(Record) != recordBytes) throw std::invalid_argument("Binary record size mismatch");
        if (first > length || count > length - first) throw std::out_of_range("Record range");
        if (!count) return;
        constexpr auto maximum = static_cast<std::size_t>(std::numeric_limits<std::streamsize>::max());
        if (count > maximum / sizeof(Record) ||
            first > static_cast<std::size_t>(std::numeric_limits<std::streamoff>::max()) / sizeof(Record))
            throw std::length_error("Binary record read exceeds stream limits");
        input.seekg(static_cast<std::streamoff>(first * sizeof(Record)));
        if (!input || !input.read(reinterpret_cast<char*>(dest),
                                  static_cast<std::streamsize>(count * sizeof(Record))))
            throw std::runtime_error("Error reading binary records");
    }
private:
    mutable std::ifstream input;
    std::size_t recordBytes{};
    std::size_t records{};
    std::size_t nextSample{};
};

#endif // BINARYPARSERHEADERDEF
