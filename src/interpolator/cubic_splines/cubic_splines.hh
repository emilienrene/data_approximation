#ifndef CUBICSPLINESHEADERDEF
#define CUBICSPLINESHEADERDEF

#include "../interpolator.hh"
#include "../../data_set/data_set.hh"
#include "../../streamable/spline_coefficients.hh"
#include "../../streamable/temporary_directory.hh"
#include <functional>
#include <memory>

/** Fit one C² cubic spline to all knots in the dataset. */
class CubicSplines : public Interpolator {
public:
    /// Endpoint at which to impose a boundary rule.
    enum class End { left, right };

    /// Geometry available to a boundary rule, ordered from the endpoint inward.
    struct BoundaryContext {
        End end; ///< Endpoint being constrained.
        std::size_t intervals; ///< Number of intervals in the selected dataset.
        double width; ///< Width of the outermost interval.
        double slope; ///< Secant of the outermost interval, in increasing x.
        double nextWidth; ///< Width of the next interval, or zero if absent.
    };

    /// Linear equation in endpoint-inward knot curvatures.
    struct BoundaryEquation {
        double endpoint; ///< Multiplier of the endpoint curvature.
        double neighbor; ///< Multiplier of the adjacent knot curvature.
        double next; ///< Multiplier two knots inward. Use zero for one interval.
        double rhs; ///< Right-hand side of the equation.
    };

    /// Callable supplying one local equation with a nonzero endpoint multiplier.
    /// The combined system must admit elimination without zero pivots.
    using BoundaryRule = std::function<BoundaryEquation(const BoundaryContext&)>;

    /// Pair of independently configurable endpoint rules.
    struct BoundaryConditions {
        BoundaryRule left; ///< Rule for the first knot.
        BoundaryRule right; ///< Rule for the last knot.

        /// @return Zero curvature at both endpoints.
        static BoundaryConditions natural();

        /// @param leftSlope Prescribed slope at the first knot.
        /// @param rightSlope Prescribed slope at the last knot.
        /// @return Rules enforcing the given endpoint slopes.
        static BoundaryConditions clamped(double leftSlope = 0, double rightSlope = 0);

        /// @return Not-a-knot rules at both ends. Two knots give a line and three give a parabola.
        static BoundaryConditions not_a_knot();
    };

    /// Fit with the supplied boundary conditions.
    /// @param data Borrowed knots. The dataset must outlive the fit.
    /// @param boundaries Rules for the two endpoints.
    /// @param chunkIntervals Positive maximum number of intervals per disk-solver block.
    CubicSplines(DataSet& data, BoundaryConditions boundaries, std::size_t chunkIntervals = 4096);
    /// Release the fitted coefficients and any temporary solver files.
    ~CubicSplines() override;

    /// @copydoc Interpolator::compute
    DataPoint compute(double x) override;
    //! Refit using every knot in the dataset.
    void compute_coefficients() override;
    /// @copydoc Interpolator::write_coefficients
    void write_coefficients(std::ostream& output) const override;

    /// @param value Prescribed first derivative in increasing x.
    /// @return Boundary rule enforcing the given slope.
    static BoundaryRule prescribed_slope(double value);

    /// @param value Prescribed second derivative.
    /// @return Boundary rule enforcing the given curvature. Zero gives a natural endpoint.
    static BoundaryRule prescribed_curvature(double value);

    /// @return Boundary rule matching third derivatives across the outer interior knot.
    /// @throws std::invalid_argument When evaluated on a dataset with fewer than three knots.
    /// Use BoundaryConditions::not_a_knot() to apply the condition at both ends.
    static BoundaryRule not_a_knot();

private:
    /* Members */
    DataSet& dataSet;
    BoundaryConditions boundaries;
    std::size_t chunkIntervals;
    std::vector<SplinePolynomial> polynomials;
    scratch_files::Directory scratch{nullptr, &scratch_files::remove_directory};
    std::unique_ptr<SplineCoefficients> file;
};

#endif // CUBICSPLINESHEADERDEF
