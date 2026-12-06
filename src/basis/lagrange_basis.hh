#ifndef LAGRANGEBASISHEADERDEF
#define LAGRANGEBASISHEADERDEF

/* -------------------------------------------------------------------------- */
#include "basis.hh"

/// Global Lagrange cardinal polynomials for the selected knots.
class LagrangeBasis : public Basis
{

  /* ------------------------------------------------------------------------ */
  /* Methods                                                                  */
  /* ------------------------------------------------------------------------ */

public:
  //! Evaluate one cardinal polynomial per knot, in dataset order.
  std::vector<double> evaluate_basis(double x) override;
 
  //! This allows to build the LagrangeBasis object using the Basis constructor
  using Basis::Basis;
};

/* -------------------------------------------------------------------------- */
#endif //LAGRANGEBASISHEADERDEF
