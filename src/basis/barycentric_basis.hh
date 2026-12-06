#ifndef BARYCENTRICBASISHEADERDEF
#define BARYCENTRICBASISHEADERDEF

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
  //! Build the cardinal basis for every sample in the dataset.
  explicit BarycentricBasis(DataSet& data);

  //! Recompute the weights from all sample coordinates.
  void compute_weights();

  /// Return the logarithm of the absolute barycentric weight at node i.
  long double log_weight(std::size_t i) const;

  //! This method takes an x-coordinate as input, then returns the correct basis functions computed at that specific x-point, sorted in a vector such as [basis_1(x), basis_2(x)].
  std::vector<double> evaluate_basis(double x);


  /* ------------------------------------------------------------------------ */
  /* Members                                                                  */
  /* ------------------------------------------------------------------------ */

private:

  //! Sample coordinates and logarithms of the absolute barycentric weights.
  std::vector<double> nodes;
  std::vector<long double> logWeights;

/* -------------------------------------------------------------------------- */
};

#endif //BARYCENTRICBASISHEADERDEF
