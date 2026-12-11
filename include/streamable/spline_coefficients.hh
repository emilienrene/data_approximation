/// @file spline_coefficients.hh
#ifndef SPLINECOEFFICIENTSHEADERDEF
#define SPLINECOEFFICIENTSHEADERDEF
#include "record_parser/binary_parser.hh"
#include "streamable/streamable.hh"
#include "streamable/temporary_directory.hh"
#include "types/spline_polynomial.hh"
#include <filesystem>

/**
 * Access the four polynomial coefficients for each spline interval on disk.
 */
class SplineCoefficients : public Streamable<SplinePolynomial> {
public:

    /* ------------------------------------------------------------------------ */
    /* Constructors/Destructors                                                 */
    /* ------------------------------------------------------------------------ */

    /**
     * Open the file containing polynomial coefficients.
     *
     * @param filePath Binary file containing one cubic coefficient record per interval.
     * @param owner Optional directory owner moved into this object. If supplied,
     *     destruction closes the reader before removing the directory.
     */
    explicit SplineCoefficients(const std::filesystem::path& filePath,
                                scratch_files::Directory owner = {nullptr, &scratch_files::remove_directory});

    /* ------------------------------------------------------------------------ */
    /* Methods                                                                  */
    /* ------------------------------------------------------------------------ */

    /**
     * Return the number of records in this view.
     *
     * @return Number of stored cubic polynomials.
     */
    std::size_t size() const;
    /// @return Number of intervals represented by the stored polynomials.
    std::size_t interval_count() const;
    /**
     * Read an indexed block without advancing the coefficient stream.
     *
     * @param first Zero-based first interval, or size() for an empty block.
     * @param count Maximum number of polynomials requested.
     * @return Available polynomials in interval order.
     * @throws std::out_of_range If first exceeds size().
     */
    std::vector<SplinePolynomial> read_intervals(std::size_t first, std::size_t count) const;
    /**
     * Read the coefficients for a single interval without advancing the stream cursor.
     *
     * @param index Zero-based interval index.
     * @return Coefficients in ascending powers of the offset from the left knot.
     */
    SplinePolynomial at(std::size_t index) const;

    /// @copydoc Streamable::chunk_streamer
    std::vector<SplinePolynomial> chunk_streamer(std::size_t count = 4096) override;
    /// Set the starting interval for the next chunk read.
    /// @param first Zero-based interval, or size() for end of stream.
    /// @throws std::out_of_range If first exceeds size().
    void seek_interval(std::size_t first);
    /// Restart sequential reads at the first stored polynomial.
    void rewind();

private:
    /// Index of the next interval consumed by sequential reads.
    std::size_t nextInterval{};

    /* ------------------------------------------------------------------------ */
    /* Members                                                                  */
    /* ------------------------------------------------------------------------ */

    //! Declared before the reader so the file closes before directory cleanup.
    scratch_files::Directory owner;
    //! Owns an input stream and a record count. Coefficients stay in the file.
    BinaryParser<SplinePolynomial> reader;
};

#endif // SPLINECOEFFICIENTSHEADERDEF
