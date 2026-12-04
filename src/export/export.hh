#ifndef __EXPORT__HH__
#define __EXPORT__HH__

/* -------------------------------------------------------------------------- */
#include "../data_set/r_a_m_data_set.hh"
#include "../interpolator/interpolator.hh"
#include "../types/interval.hh"

/**
 * Shared parent which prepares interpolated data for visualization and dumping
 */

class Export
{

  /* ------------------------------------------------------------------------ */
  /* Methods                                                                  */
  /* ------------------------------------------------------------------------ */

public:
  //! Construct the sampled dataset over the requested range, including both endpoints
  Export(Interpolator& interpolator, Interval bounds, double step);
  virtual ~Export() = default;

private:
  //! Query the interpolator at each sampling position and propagate interpolation errors
  RAMDataSet generate_dataset(Interpolator& interpolator, Interval bounds, double step);

  /* ------------------------------------------------------------------------ */
  /* Members                                                                  */
  /* ------------------------------------------------------------------------ */

protected:
  //! Sampled points shared by the output implementations
  RAMDataSet interpolatedData;
};

/* -------------------------------------------------------------------------- */
#endif //__EXPORT__HH__
