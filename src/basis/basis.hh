#ifndef BASISHEADERDEF
#define BASISHEADERDEF

/* -------------------------------------------------------------------------- */
#include "../data_set/data_set.hh"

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
  //! Constructor & destructor
  explicit Basis(DataSet& data);
  virtual ~Basis() = default;

  //! Evaluates basis functions for each method, see documentation under each method's header file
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
