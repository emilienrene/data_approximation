/// @file spline_coefficients.hh
#ifndef SPLINECOEFFICIENTSHEADERDEF
#define SPLINECOEFFICIENTSHEADERDEF
#include "../point_parser/binary_parser.hh"
#include "streamable.hh"
#include <array>
#include <filesystem>

//! Coefficients of 1, (x - x_i), (x - x_i)^2, (x - x_i)^3.
using SplinePolynomial = std::array<double, 4>;

/**
 * Access the four polynomial coefficients for each spline interval on disk.
 */
class SplineCoefficients : public Streamable<SplinePolynomial> {
public:

    /* ------------------------------------------------------------------------ */
    /* Constructors/Destructors                                                 */
    /* ------------------------------------------------------------------------ */

    //! Open the file containing polynomial coefficients.
    /// @param filePath Binary file containing one cubic coefficient record per interval.
    explicit SplineCoefficients(const std::filesystem::path& filePath);

    /* ------------------------------------------------------------------------ */
    /* Methods                                                                  */
    /* ------------------------------------------------------------------------ */

    //! Return the number of records in this view.
    /// @return Number of stored cubic polynomials.
    std::size_t size() const;
    /// @copydoc Streamable::interval_count
    std::size_t interval_count() const override;
    /// @copydoc Streamable::read_intervals
    std::vector<SplinePolynomial> read_intervals(std::size_t first, std::size_t count) const override;
    //! Read the coefficients for a single interval without advancing the stream cursor.
    /// @param index Zero-based interval index.
    /// @return Coefficients in ascending powers of the offset from the left knot.
    SplinePolynomial at(std::size_t index) const;

    /// @copydoc Streamable::chunk_streamer
    std::vector<SplinePolynomial> chunk_streamer(std::size_t count = 4096) override;
    /// @copydoc Streamable::rewind
    void rewind() override;

private:
    std::size_t nextInterval{};

    /* ------------------------------------------------------------------------ */
    /* Members                                                                  */
    /* ------------------------------------------------------------------------ */

    //! Owns an input stream and a record count. Coefficients stay in the file.
    BinaryParser reader;
};

#endif // SPLINECOEFFICIENTSHEADERDEF
