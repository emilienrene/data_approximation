/// @file basis/basis.hh
#ifndef BASISHEADERDEF
#define BASISHEADERDEF

/* -------------------------------------------------------------------------- */
#include "data_set/data_set.hh"

#include <vector>

/**
 * Evaluate interpolation basis functions on a borrowed dataset.
 */

template<std::size_t N = 1, std::size_t M = 1>
class Basis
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
  explicit Basis(DataSet<N, M>& data);
  /// Destroy a basis through its polymorphic interface.
  virtual ~Basis();

  /**
   * Evaluate the basis at a selected coordinate.
   *
   * @param x Coordinate within the sampled domain.
   * @return Basis values in the order expected by the corresponding interpolator.
   */
  virtual std::vector<double> evaluate_basis(typename DataPoint<N, M>::Input x) = 0;

  /* ------------------------------------------------------------------------ */
  /* Members                                                                  */
  /* ------------------------------------------------------------------------ */

protected:
  //! Knots defining the basis. The dataset must outlive this object.
  DataSet<N, M>& dataSet;
};

/* -------------------------------------------------------------------------- */
#include "basis/basis.cc"

#endif //BASISHEADERDEF
