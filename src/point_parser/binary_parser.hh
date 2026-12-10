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

    /**
     * Start reading points from the supplied stream.
     *
     * @param input Stream supplying the sample records. It must outlive reads from it.
     */
    explicit BinaryParser(std::istream& input);

    /**
     * Own a seekable file of fixed-size records (sample pairs by default).
     *
     * @param path File to open for indexed record reads.
     * @param recordBytes Positive byte width of one record. Defaults to a sample pair.
     */
    explicit BinaryParser(const std::filesystem::path& path, std::size_t recordBytes = 2 * sizeof(double));

    /* ------------------------------------------------------------------------ */
    /* Methods                                                                  */
    /* ------------------------------------------------------------------------ */

    /// @copydoc PointParser::readNext
    std::optional<DataPoint> readNext() override;

    /**
     * Release the owned file, if any, and restart on a borrowed sample stream.
     *
     * @param input Stream to borrow for subsequent sequential reads.
     */
    void begin(std::istream& input) override;
    /**
     * Return the number of fixed-width records in the backing file.
     *
     * @return Number of complete fixed-width records in the owned file.
     */
    std::size_t record_count() const;

    /**
     * Read from the owned file without advancing sequential sample traversal.
     *
     * @tparam Record Trivially copyable type matching the file record width.
     *     DataPoint is decoded from two native doubles and validated.
     * @param first Zero-based index of the first record.
     * @param count Number of consecutive records to copy.
     * @param[out] dest Caller-provided storage for at least count records.
     *     If a read or validation fails, earlier records may already have been written.
     * @throws std::out_of_range If the requested block extends past the file.
     * @throws std::invalid_argument If the record width differs or a point is invalid.
     */
    template<class Record>
    void read_records(std::size_t first, std::size_t count, Record* dest) const;
private:
    void seek_records(std::size_t first, std::size_t count, std::size_t elementBytes) const;
    void read_points(std::size_t first, std::size_t count, DataPoint* dest) const;
    void read_record_bytes(std::size_t first, std::size_t count, std::size_t elementBytes, char* dest) const;
    mutable std::ifstream input;
    std::size_t recordBytes{};
    std::size_t records{};
    std::size_t nextSample{};
};

#include "binary_parser_templates.cc"

#endif // BINARYPARSERHEADERDEF
