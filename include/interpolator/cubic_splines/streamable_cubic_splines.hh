/// @file include/interpolator/cubic_splines/streamable_cubic_splines.hh
#ifndef STREAMABLECUBICSPLINESHEADERDEF
#define STREAMABLECUBICSPLINESHEADERDEF

/* -------------------------------------------------------------------------- */
#include "interpolator/cubic_splines/cubic_splines.hh"
#include "streamable/temporary_directory.hh"
#include <memory>

/**
 * Fit one global C² spline using disk-backed forward elimination and backward substitution.
 */
class StreamableCubicSplines : public Interpolator
{

    /* ------------------------------------------------------------------------ */
    /* Methods                                                                  */
    /* ------------------------------------------------------------------------ */

public:
    /// Shared endpoint equation configuration used by the regular spline solver.
    using BoundaryConditions = CubicSplines::BoundaryConditions;

    /// Fit a streamable dataset without keeping all solver rows or coefficients in RAM.
    /// @param data Borrowed dataset implementing Streamable<DataPoint>; it must outlive this fit.
    /// @param boundaries Endpoint rules applied only at the global ends, never at chunk joins.
    /// @param chunkIntervals Positive maximum number of intervals per solver block.
    StreamableCubicSplines(DataSet& data, BoundaryConditions boundaries, std::size_t chunkIntervals = 4096);
    /// Release coefficient readers before removing the temporary solver directory.
    ~StreamableCubicSplines() override;
    /// @copydoc Interpolator::compute
    DataPoint compute(double x) override;
    /// @copydoc Interpolator::compute_coefficients
    void compute_coefficients() override;
    /// @copydoc Interpolator::write_coefficients
    void write_coefficients(std::ostream& output) const override;

    /* ------------------------------------------------------------------------ */
    /* Members                                                                  */
    /* ------------------------------------------------------------------------ */

private:
    /// Borrowed knots; the dataset must outlive the fit.
    DataSet& dataSet;
    /// Endpoint equations shared with the other spline implementation.
    BoundaryConditions boundaries;
    /// Maximum number of intervals held in each disk block.
    std::size_t chunkIntervals;
    /// Owned temporary directory removed after the coefficient reader is released.
    scratch_files::Directory scratch{nullptr, &scratch_files::remove_directory};
    /// Reader for the globally solved coefficient records on disk.
    std::unique_ptr<SplineCoefficients> file;
};

/* -------------------------------------------------------------------------- */
#endif // STREAMABLECUBICSPLINESHEADERDEF
