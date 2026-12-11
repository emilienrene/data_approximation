/// @file interpolator/lagrange.hh
#ifndef LAGRANGEHEADERDEF
#define LAGRANGEHEADERDEF

/* -------------------------------------------------------------------------- */
#include "types/data_point.hh"
#include "interpolator/interpolator.hh"
#include "data_set/r_a_m_data_set.hh"
#include "basis/lagrange_basis.hh"

#include <vector>

/**
 * The Lagrange Interpolator object can compute the y-coordinate associated with a queried x-coordinate using the basis module
 */

class Lagrange : public Interpolator<>
{

  /* ------------------------------------------------------------------------ */
  /* Methods                                                                   */
  /* ------------------------------------------------------------------------ */

public:
  /// @copydoc Interpolator::compute
  ScalarDataPoint compute(double x) override;

  /**
   * Fit the global interpolating polynomial through the supplied knots.
   *
   * @param data Borrowed RAM dataset that must outlive the interpolator.
   */
  explicit Lagrange(RAMDataSet<>& data);

  //! Store the ordinate of each knot as its cardinal basis coefficient.
  void compute_coefficients() override;
  /// @copydoc Interpolator::write_coefficients
  void write_coefficients(std::ostream& output) const override;

  /* ------------------------------------------------------------------------ */
  /* Members                                                                   */
  /* ------------------------------------------------------------------------ */

private:
  //! Dataset supplying the samples used for interpolation.
  DataSet<>& dataSet;
  //! Vector containing the basis function values which are weighted by their respective coefficients
  LagrangeBasis basis;

  //! Vector containing the coefficients which are used to weight each basis function
  std::vector<double> coefficients;
};

/* -------------------------------------------------------------------------- */
#endif //LAGRANGEHEADERDEF
