/// @file basis/cubic_splines_basis.hh
#ifndef CUBICSPLINESBASISHEADERDEF
#define CUBICSPLINESBASISHEADERDEF

/* -------------------------------------------------------------------------- */
#include "basis/basis.hh"

/**
 * This file contains the basis function for a cubic splines interpolator. The Interpolator will call CubicSplines, which will use coefficients to weight at sum of basis functions, herein defined and computed for specific instances.
 */

class CubicSplinesBasis : public Basis<>
{

  /* ------------------------------------------------------------------------ */
  /* Methods                                                                  */
  /* ------------------------------------------------------------------------ */

public:
  /**
   * Evaluate the basis at a selected coordinate.
   *
   * @param x Coordinate within the sampled domain.
   * @return The values 1, t, t squared and t cubed, where t is x minus the left knot.
   */
  std::vector<double> evaluate_basis(double x) override;

  /// @copydoc Basis::Basis(DataSet&)
  using Basis<>::Basis;
};

/* -------------------------------------------------------------------------- */
#endif //CUBICSPLINESBASISHEADERDEF
