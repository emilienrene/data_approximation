#ifndef __BASIS__HH__
#define __BASIS__HH__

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
  virtual std::vector<double> evaluate_basis(double x);

  /* ------------------------------------------------------------------------ */
  /* Members                                                                  */
  /* ------------------------------------------------------------------------ */

protected:
  //! Documentation TODO
  DataSet& dataSet;
};

/* -------------------------------------------------------------------------- */
#endif //__BASIS__HH__
