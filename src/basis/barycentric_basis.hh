#ifndef __BARYCENTRIC_BASIS__HH__
#define __BARYCENTRIC_BASIS__HH__

/* -------------------------------------------------------------------------- */
#include "basis.hh"

#include <vector>

/**
 * This file contains the basis function for a Barycentric interpolator. The Interpolator will call Barycentric, which will use coefficients to weight at sum of basis functions, herein defined and computed for specific instances.
 */

class BarycentricBasis : public Basis
{

  /* ------------------------------------------------------------------------ */
  /* Methods                                                                  */
  /* ------------------------------------------------------------------------ */

public:
  //! This method takes an x-coordinate as input, then returns the correct basis functions computed at that specific x-point, sorted in a vector such as [basis_1(x), basis_2(x)].
  std::vector<double> evaluate_basis(double x);
  //! These members are the bounds within which the interpolator builds the interpolation function
  double leftBound;
  double rightBound;

/* -------------------------------------------------------------------------- */
};

#endif //__BARYCENTRIC_BASIS__HH__
