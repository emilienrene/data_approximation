#ifndef BASISHEADERDEF
#define BASISHEADERDEF

/* -------------------------------------------------------------------------- */
#include "../data_set/data_set.hh"

#include <vector>

/**
 * Documentation TODO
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
  //! Documentation TODO
  DataSet& dataSet;
};

/* -------------------------------------------------------------------------- */
#endif //BASISHEADERDEF
