/// @file basis/barycentric_basis.hh
#ifndef BARYCENTRICBASISHEADERDEF
#define BARYCENTRICBASISHEADERDEF

/* -------------------------------------------------------------------------- */
#include "basis/basis.hh"

#include <vector>

/**
 * This file contains the basis function for a Barycentric interpolator. The Interpolator will call Barycentric, which will use coefficients to weight at sum of basis functions, herein defined and computed for specific instances.
 */

class BarycentricBasis : public Basis<>
{

  /* ------------------------------------------------------------------------ */
  /* Methods                                                                  */
  /* ------------------------------------------------------------------------ */

public:
  /**
   * Bind the basis to its knots.
   *
   * @param data Borrowed dataset that must outlive the basis.
   */
  explicit BarycentricBasis(DataSet<>& data);

  //! Recompute the weights from all sample coordinates.
  void compute_weights();

  /**
   * Return the logarithm of the absolute barycentric weight at node i.
   *
   * @param i Zero-based knot index.
   * @return Natural logarithm of the absolute barycentric weight.
   */
  long double log_weight(std::size_t i) const;

  /**
   * Evaluate the basis at a selected coordinate.
   *
   * @param x Finite coordinate, including outside the sampled domain for extrapolation.
   * @return One normalized cardinal weight per knot, in dataset order.
   */
  std::vector<double> evaluate_basis(double x) override;


  /* ------------------------------------------------------------------------ */
  /* Members                                                                  */
  /* ------------------------------------------------------------------------ */

private:

  //! Sample coordinates and logarithms of the absolute barycentric weights.
  std::vector<double> nodes;
  /// Logarithmic magnitudes of the barycentric weights in knot order.
  std::vector<long double> logWeights;

/* -------------------------------------------------------------------------- */
};

#endif //BARYCENTRICBASISHEADERDEF
