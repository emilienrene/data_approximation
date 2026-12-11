/// @file basis/basis.hh
#ifndef BASISHEADERDEF
#define BASISHEADERDEF

/* -------------------------------------------------------------------------- */
#include "data_set/data_set.hh"

#include <vector>

/**
 * Evaluate interpolation basis functions on a borrowed dataset.
 */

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
  explicit Basis(DataSet& data);
  /// Destroy a basis through its polymorphic interface.
  virtual ~Basis();

  /**
   * Evaluate the basis at a selected coordinate.
   *
   * @param x Coordinate within the sampled domain.
   * @return Basis values in the order expected by the corresponding interpolator.
   */
  virtual std::vector<double> evaluate_basis(double x) = 0;

  /* ------------------------------------------------------------------------ */
  /* Members                                                                  */
  /* ------------------------------------------------------------------------ */

protected:
  //! Knots defining the basis. The dataset must outlive this object.
  DataSet& dataSet;
};

/* -------------------------------------------------------------------------- */
#endif //BASISHEADERDEF
