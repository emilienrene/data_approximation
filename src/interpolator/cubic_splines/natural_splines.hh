#ifndef __NATURAL__SPLINES__HH__
#define __NATURAL__SPLINES__HH__

/* -------------------------------------------------------------------------- */
#include "cubic_splines.hh"

/**
 * Documentation TODO
 */

class NaturalSplines : public CubicSplines
{

  /* ------------------------------------------------------------------------ */
  /* Methods                                                                   */
  /* ------------------------------------------------------------------------ */

public:
  //! Constructor
  explicit NaturalSplines(DataSet& data, DataPoint left, DataPoint right);

protected:
  //! Documentation TODO
  void apply_boundary_conditions(
      std::vector<double>& lower,
      std::vector<double>& diagonal,
      std::vector<double>& upper,
      std::vector<double>& rhs) override;

  /* ------------------------------------------------------------------------ */
  /* Members                                                                   */
  /* ------------------------------------------------------------------------ */
};

/* -------------------------------------------------------------------------- */
#endif //__NATURAL__SPLINES__HH__
