#ifndef __BARYCENTRIC__HH__
#define __BARYCENTRIC__HH__

/* -------------------------------------------------------------------------- */
#include "../types/data_point.hh"
#include "interpolator.hh"
#include "../basis/barycentric_basis.hh"

#include <vector>

/**
 * The Barycentric Interpolator object can compute the y-coordinate associated with a queried x-coordinate using the basis module
 */

class Barycentric : public Interpolator
{

  /* ------------------------------------------------------------------------ */
  /* Methods                                                                   */
  /* ------------------------------------------------------------------------ */

public:
  //! Method which computes the y-coordinate associated with the queried x-coordinate based on coefficients and basis/
  DataPoint compute(double x);

  //! Constructor which initializes the coefficients member and the custom interpolation range
  explicit Barycentric(DataSet& data, DataPoint left, DataPoint right);

  //! Method which collects sample y-values in increasing x order within the bounds
  void compute_coefficients(DataPoint leftBound, DataPoint rightBound);

  /* ------------------------------------------------------------------------ */
  /* Members                                                                   */
  /* ------------------------------------------------------------------------ */

private:
  //! Vector containing the basis function values which are weighted by their respective coefficients
  BarycentricBasis basis;

  //! Vector containing the coefficients which are used to weight each basis function
  std::vector<double> coefficients;

  //! These members are the bounds within which the interpolator builds the interpolation function
  DataPoint leftBound;
  DataPoint rightBound;
};

/* -------------------------------------------------------------------------- */
#endif //__BARYCENTRIC__HH__
