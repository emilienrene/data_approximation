#ifndef CUBICSPLINESHEADERDEF
#define CUBICSPLINESHEADERDEF

#include "../interpolator.hh"
#include "../../data_set/data_set.hh"
#include "../../streamable/spline_coefficients.hh"
#include "../../streamable/temporary_directory.hh"
#include <memory>

/** Fit one C² cubic spline to all knots in the dataset. */
class CubicSplines : public Interpolator {
public:
    /* Constructors/Destructors */
    //! Default to zero slope at both endpoints (clamped).
    explicit CubicSplines(DataSet& data,
                 std::size_t chunkIntervals = 4096);
    ~CubicSplines() override;

    /* Methods */
    //! Evaluate the fitted polynomial on the interval containing x.
    DataPoint compute(double x) override;
    //! Refit using every knot in the dataset.
    void compute_coefficients() override;
    void write_coefficients(std::ostream& output) const override;

protected:
    /// Select slope or curvature as the endpoint constraint.
    enum class Derivative { first, second };
    //! Prescribe the same derivative order and value at both outer knots.
    struct EndpointCondition {
        Derivative order; ///< Derivative constrained at each endpoint.
        double value;     ///< Prescribed derivative value.
    };

    /// Fit using the endpoint rule supplied by the derived class.
    CubicSplines(DataSet& data,
                 EndpointCondition condition, std::size_t chunkIntervals = 4096);

private:
    /* Members */
    DataSet& dataSet;
    EndpointCondition condition;
    std::size_t chunkIntervals;
    std::vector<SplinePolynomial> polynomials;
    scratch_files::Directory scratch{nullptr, &scratch_files::remove_directory};
    std::unique_ptr<SplineCoefficients> file;
};

#endif // CUBICSPLINESHEADERDEF
