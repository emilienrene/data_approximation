/// @file basis/lagrange_basis.hh
#ifndef LAGRANGEBASISHEADERDEF
#define LAGRANGEBASISHEADERDEF

/* -------------------------------------------------------------------------- */
#include "basis/basis.hh"

/// Global Lagrange cardinal polynomials for the selected knots.
class LagrangeBasis : public Basis<>
{

  /* ------------------------------------------------------------------------ */
  /* Methods                                                                  */
  /* ------------------------------------------------------------------------ */

public:
  /**
   * Evaluate the basis at a selected coordinate.
   *
   * @param x Finite coordinate, including outside the sampled domain for extrapolation.
   * @return One Lagrange cardinal weight per knot, in dataset order.
   */
  std::vector<double> evaluate_basis(double x) override;
 
  /// @copydoc Basis::Basis(DataSet&)
  using Basis<>::Basis;
};

/* -------------------------------------------------------------------------- */
#endif //LAGRANGEBASISHEADERDEF
