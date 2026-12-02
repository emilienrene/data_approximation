#ifndef __CUBIC_SPLINES__HH__
#define __CUBIC_SPLINES__HH__

/* -------------------------------------------------------------------------- */
#include "../../types/data_point.hh"
#include "../../types/interval.hh"
#include "../../basis/cubic_splines_basis.hh"
#include "../interpolator.hh"

#include <array>
#include <map>
#include <vector>

/**
 * The Cubic Splines Interpolator object can compute the y-coordinate associated with a queried x-coordinate using the basis module
 */

class CubicSplines : public Interpolator
{

  /* ------------------------------------------------------------------------ */
  /* Methods                                                                   */
  /* ------------------------------------------------------------------------ */

public:
  //! Method which computes the y-coordinate associated with the queried x-coordinate based on coefficients and basis/
  DataPoint compute(double x);

  //! Constructor which initializes the coefficients member and the custom interpolation range
  explicit CubicSplines(DataSet& data, DataPoint left, DataPoint right);

  //! Method which collects sample y-values in increasing x order within the bounds
  void compute_coefficients(DataPoint leftBound, DataPoint rightBound);

protected:
  //! Documentation TODO
  virtual void apply_boundary_conditions(
      std::vector<double>& lower,
      std::vector<double>& diagonal,
      std::vector<double>& upper,
      std::vector<double>& rhs) = 0;

  /* ------------------------------------------------------------------------ */
  /* Members                                                                   */
  /* ------------------------------------------------------------------------ */

private:
  //! Vector containing the basis function values which are weighted by their respective coefficients
  CubicSplinesBasis basis;

  //! Vector containing the coefficients which are used to weight each basis function
  std::map<double, std::array<double, 4>> coefficients;

  //! These members are the bounds within which the interpolator builds the interpolation function
  DataPoint leftBound;
  DataPoint rightBound;
};

/* -------------------------------------------------------------------------- */
#endif //__CUBIC_SPLINES__HH__
