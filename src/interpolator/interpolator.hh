#ifndef __INTERPOLATOR__HH__
#define __INTERPOLATOR__HH__

/* -------------------------------------------------------------------------- */
#include "../data_set/data_set.hh"

/**
 * Documentation TODO
 */

class Interpolator
{

  /* ------------------------------------------------------------------------ */
  /* Methods                                                                   */
  /* ------------------------------------------------------------------------ */

public:
  //! Documentation TODO
  explicit Interpolator(DataSet& data);
  virtual ~Interpolator() = default;

  //! Documentation TODO
  virtual DataPoint compute(double x) = 0;
  //! Documentation TODO
  const DataSet& get_data_set();

  /* ------------------------------------------------------------------------ */
  /* Members                                                                   */
  /* ------------------------------------------------------------------------ */

protected:
  //! Documentation TODO
  DataSet& dataSet;
};

/* -------------------------------------------------------------------------- */
#endif //__INTERPOLATOR__HH__
