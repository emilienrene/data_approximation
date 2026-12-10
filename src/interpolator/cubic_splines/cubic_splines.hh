#ifndef CUBICSPLINESHEADERDEF
#define CUBICSPLINESHEADERDEF

#include "../interpolator.hh"
#include "../../data_set/data_set.hh"
#include "../../streamable/spline_coefficients.hh"
#include <functional>
#include <memory>

template<std::size_t N = 1, std::size_t M = 1>
class CubicSplines;

/**
 * Fit a C² cubic spline with independently specified endpoint equations.
 * Each interval uses a cubic in powers of the distance from its left knot.
 * RAM fits retain coefficients in memory. Streamed fits store them in a
 * temporary binary file.
 */
template<>
class CubicSplines<1, 1> : public Interpolator<> {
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

    /**
     * Linear equation in endpoint-inward knot curvatures.
     * The equation is endpoint * M0 + neighbor * M1 + next * M2 = rhs,
     * where M0 is the endpoint second derivative and the other curvatures
     * are taken in order toward the interior.
     */
    struct BoundaryEquation {
        double endpoint; ///< Multiplier of the endpoint curvature.
        double neighbor; ///< Multiplier of the adjacent knot curvature.
        double next; ///< Multiplier two knots inward. Use zero for one interval.
        double rhs; ///< Right-hand side of the equation.
    };

    /**
     * Callable supplying one local equation with a nonzero endpoint multiplier.
     * The combined system must admit elimination without zero pivots.
     */
    using BoundaryRule = std::function<BoundaryEquation(const BoundaryContext&)>;

    /// Pair of independently configurable endpoint rules.
    struct BoundaryConditions {
        BoundaryRule left; ///< Rule for the first knot.
        BoundaryRule right; ///< Rule for the last knot.

        /// @return Zero curvature at both endpoints.
        static BoundaryConditions natural();

        /**
         * @param leftSlope Prescribed slope at the first knot.
         * @param rightSlope Prescribed slope at the last knot.
         * @return Rules enforcing the given endpoint slopes.
         */
        static BoundaryConditions clamped(double leftSlope = 0, double rightSlope = 0);

        /// @return Not-a-knot rules at both ends. Two knots give a line and three give a parabola.
        static BoundaryConditions not_a_knot();
    };

    /**
     * Fit with the supplied boundary conditions.
     *
     * @param data Borrowed knots in strictly increasing x order. The dataset
     *     must outlive the fit. Disk datasets rewind the selected view before
     *     fitting. Other streamable datasets start at their current position.
     * @param boundaries Rules for the two endpoints.
     * @param chunkIntervals Positive maximum number of intervals per disk-solver block.
     * @throws std::invalid_argument If either endpoint rule is missing, the
     *     chunk size is zero, or fewer than two knots are available.
     */
    CubicSplines(DataSet<>& data, BoundaryConditions boundaries = BoundaryConditions::natural(), std::size_t chunkIntervals = 4096);
    /// Release the fitted coefficients and any temporary solver files.
    ~CubicSplines() override;

    /**
     * Consume a finite knot stream from its current position and fit one cubic per interval.
     * Reads until the source signals end of stream. A failed fit may leave
     * the source partly consumed.
     *
     * @param source Borrowed stream of strictly increasing knots. Each pair of
     *     consecutive blocks shares one identical endpoint. An empty block
     *     signals end of stream.
     * @param boundaries Rules for the two endpoints.
     * @param chunkIntervals Positive maximum interval count per requested block.
     * @return An owning pointer to the file-backed polynomials. Each record is
     *     ordered by ascending powers of x minus the interval's left knot.
     *     Keep the knot coordinates separately for lookup by x. Destroying the
     *     result closes its file and removes its temporary directory.
     * @throws std::invalid_argument If the endpoint rules, chunk size or
     *     available knots are invalid.
     * @throws std::runtime_error If blocks fail to share their endpoint, an
     *     elimination pivot is invalid, or temporary file I/O fails.
     */
    static std::unique_ptr<SplineCoefficients> fit_stream(Streamable<ScalarDataPoint>& source,
                                                          const BoundaryConditions& boundaries,
                                                          std::size_t chunkIntervals = 4096);

    /// @copydoc Interpolator::compute
    ScalarDataPoint compute(double x) override;
    //! Refit using every knot. Each successful disk fit leaves the sequential cursor at the end.
    void compute_coefficients() override;
    /// @copydoc Interpolator::write_coefficients
    void write_coefficients(std::ostream& output) const override;

    /**
     * @param value Prescribed first derivative in increasing x.
     * @return Boundary rule enforcing the given slope.
     */
    static BoundaryRule prescribed_slope(double value);

    /**
     * @param value Prescribed second derivative.
     * @return Boundary rule enforcing the given curvature. Zero gives a natural endpoint.
     */
    static BoundaryRule prescribed_curvature(double value);

    /**
     * @return Boundary rule matching third derivatives across the outer interior knot.
     * @throws std::invalid_argument When evaluated on a dataset with fewer than three knots.
     * Use BoundaryConditions::not_a_knot() to apply the condition at both ends.
     */
    static BoundaryRule not_a_knot();

private:
    template<std::size_t, std::size_t> friend class CubicSplines;
    /* Members */
    DataSet<>& dataSet;
    BoundaryConditions boundaries;
    std::size_t chunkIntervals;
    std::vector<SplinePolynomial> polynomials;
    std::unique_ptr<SplineCoefficients> file;
};

/**
 * In-memory tensor product of cubic splines on a complete Cartesian grid.
 * Each axis uses natural endpoints. With one input, callers may also supply
 * the scalar solver's boundary rules, applied to each output independently.
 */
template<std::size_t N, std::size_t M>
class CubicSplines : public Interpolator<N, M> {
public:
    /// Endpoint conditions for the underlying one-dimensional solver.
    using BoundaryConditions = CubicSplines<1, 1>::BoundaryConditions;
    /// Fit natural splines along every axis of the borrowed dataset.
    explicit CubicSplines(DataSet<N, M>& data);
    /// Fit a vector-valued curve with the given endpoint conditions.
    template<std::size_t D = N, std::enable_if_t<D == 1 && N == 1, int> = 0>
    CubicSplines(DataSet<N, M>& data, BoundaryConditions boundaries);
    /// @copydoc Interpolator::compute_coefficients
    void compute_coefficients() override;
    /// @copydoc Interpolator::compute
    DataPoint<N, M> compute(typename DataPoint<N, M>::Input x) override;
    /// Export the cell bounds, power on each axis and coefficient per output.
    void write_coefficients(std::ostream& output) const override;

private:
    DataSet<N, M>& dataSet;
    BoundaryConditions boundaries;
    std::array<std::vector<double>, N> axes;
    std::vector<std::array<double, M>> coefficients;
};

#include "tensor_splines.cc"

#endif // CUBICSPLINESHEADERDEF
