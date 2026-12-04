#ifndef __INTERPOLATOR__HH__
#define __INTERPOLATOR__HH__

/* -------------------------------------------------------------------------- */
#include "../data_set/data_set.hh"

/**
 * Generic parent object Interpolator
 */

class Interpolator
{

  /* ------------------------------------------------------------------------ */
  /* Methods                                                                   */
  /* ------------------------------------------------------------------------ */

public:
  //! Constructor and destructor
  explicit Interpolator(DataSet& data);
  virtual ~Interpolator() = default;

  //! Virtual method to compute an y-coordinate for a queried x-coordinate
  virtual DataPoint compute(double x) = 0;

  /* ------------------------------------------------------------------------ */
  /* Members                                                                   */
  /* ------------------------------------------------------------------------ */

protected:
  //! Reference to the pre-existing DataSet object
  DataSet& dataSet;
};

/* -------------------------------------------------------------------------- */
#endif //__INTERPOLATOR__HH__
