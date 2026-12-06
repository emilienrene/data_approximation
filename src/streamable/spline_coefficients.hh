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
    explicit SplineCoefficients(const std::filesystem::path& filePath);

    /* ------------------------------------------------------------------------ */
    /* Methods                                                                  */
    /* ------------------------------------------------------------------------ */

    //! Return the number of records in this view.
    std::size_t size() const { return reader.record_count(); }
    std::size_t interval_count() const override { return size(); }
    std::vector<SplinePolynomial> read_intervals(std::size_t first, std::size_t count) const override;
    //! Read the coefficients for a single interval without advancing the stream cursor.
    SplinePolynomial at(std::size_t index) const;

    std::vector<SplinePolynomial> chunk_streamer(std::size_t count = 4096) override {
        return Streamable<SplinePolynomial>::chunk_streamer(count);
    }
    void rewind() override { Streamable<SplinePolynomial>::rewind(); }

private:

    /* ------------------------------------------------------------------------ */
    /* Members                                                                  */
    /* ------------------------------------------------------------------------ */

    //! Owns an input stream and a record count. Coefficients stay in the file.
    BinaryParser reader;
};

#endif // SPLINECOEFFICIENTSHEADERDEF
