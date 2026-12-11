/// @file include/interpolator/cubic_splines/cubic_splines.hh
#ifndef CUBICSPLINESHEADERDEF
#define CUBICSPLINESHEADERDEF

/* -------------------------------------------------------------------------- */
#include "interpolator/interpolator.hh"
#include "data_set/data_set.hh"
#include "streamable/spline_coefficients.hh"
#include <functional>

/**
 * Fit one global C² cubic spline using an in-memory system and coefficient table.
 */
class CubicSplines : public Interpolator
{

    /* ------------------------------------------------------------------------ */
    /* Boundary conditions                                                      */
    /* ------------------------------------------------------------------------ */

public:
    /// Endpoint at which to impose a boundary rule.
    enum class End { left, right };

    /// Geometry available to a boundary rule, ordered from the endpoint inward.
    struct BoundaryContext
    {
        End end; ///< Endpoint being constrained.
        std::size_t intervals; ///< Number of intervals in the selected dataset.
        double width; ///< Width of the outermost interval.
        double slope; ///< Secant of the outermost interval, in increasing x.
        double nextWidth; ///< Width of the next interval, or zero if absent.
    };

    /// Linear equation in endpoint-inward knot curvatures.
    struct BoundaryEquation
    {
        double endpoint; ///< Multiplier of the endpoint curvature.
        double neighbor; ///< Multiplier of the adjacent knot curvature.
        double next; ///< Multiplier two knots inward. Use zero for one interval.
        double rhs; ///< Right-hand side of the equation.
    };

    /// Callable supplying one local equation with a nonzero endpoint multiplier.
    /// The combined system must admit elimination without zero pivots.
    using BoundaryRule = std::function<BoundaryEquation(const BoundaryContext&)>;

    /// Pair of independently configurable endpoint rules.
    struct BoundaryConditions
    {
        BoundaryRule left; ///< Rule for the first knot.
        BoundaryRule right; ///< Rule for the last knot.

        /* ------------------------------------------------------------------------ */
        /* Methods                                                                  */
        /* ------------------------------------------------------------------------ */

        /// @return Zero curvature at both endpoints.
        static BoundaryConditions natural();

        /// @param leftSlope Prescribed slope at the first knot.
        /// @param rightSlope Prescribed slope at the last knot.
        /// @return Rules enforcing the given endpoint slopes.
        static BoundaryConditions clamped(double leftSlope = 0, double rightSlope = 0);

        /// @return Not-a-knot rules at both ends. Two knots give a line and three give a parabola.
        static BoundaryConditions not_a_knot();
    };

    /* ------------------------------------------------------------------------ */
    /* Methods                                                                  */
    /* ------------------------------------------------------------------------ */

    /// Fit with the supplied boundary conditions.
    /// @param data Borrowed knots. The dataset must outlive the fit.
    /// @param boundaries Rules for the two endpoints.
    CubicSplines(DataSet& data, BoundaryConditions boundaries);
    /// Release the in-memory fitted coefficients.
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

    /* ------------------------------------------------------------------------ */
    /* Members                                                                  */
    /* ------------------------------------------------------------------------ */

private:
    /// Borrowed knots; the dataset must outlive the fit.
    DataSet& dataSet;
    /// Endpoint equations shared with the other spline implementation.
    BoundaryConditions boundaries;
    /// Four local-power coefficients per interval, in dataset order.
    std::vector<SplinePolynomial> polynomials;
};

/* -------------------------------------------------------------------------- */
#endif // CUBICSPLINESHEADERDEF
