#ifndef LAGRANGEHEADERDEF
#define LAGRANGEHEADERDEF

/* -------------------------------------------------------------------------- */
#include "../types/data_point.hh"
#include "interpolator.hh"
#include "../data_set/r_a_m_data_set.hh"
#include "../basis/lagrange_basis.hh"

#include <vector>

/**
 * The Lagrange Interpolator object can compute the y-coordinate associated with a queried x-coordinate using the basis module
 */

class Lagrange : public Interpolator
{

  /* ------------------------------------------------------------------------ */
  /* Methods                                                                   */
  /* ------------------------------------------------------------------------ */

public:
  //! Evaluate the weighted sum of the cardinal basis functions at x.
  DataPoint compute(double x) override;

  //! Fit the global Lagrange polynomial through all selected knots.
  explicit Lagrange(RAMDataSet& data);

  //! Store the ordinate of each knot as its cardinal basis coefficient.
  void compute_coefficients() override;
  void write_coefficients(std::ostream& output) const override;

  /* ------------------------------------------------------------------------ */
  /* Members                                                                   */
  /* ------------------------------------------------------------------------ */

private:
  //! Dataset supplying the samples used for interpolation.
  DataSet& dataSet;
  //! Vector containing the basis function values which are weighted by their respective coefficients
  LagrangeBasis basis;

  //! Vector containing the coefficients which are used to weight each basis function
  std::vector<double> coefficients;
};

/* -------------------------------------------------------------------------- */
#endif //LAGRANGEHEADERDEF
