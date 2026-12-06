#ifndef BARYCENTRICHEADERDEF
#define BARYCENTRICHEADERDEF

/* -------------------------------------------------------------------------- */
#include "../types/data_point.hh"
#include "interpolator.hh"
#include "../data_set/r_a_m_data_set.hh"
#include "../basis/barycentric_basis.hh"

#include <vector>

/**
 * The Barycentric Interpolator object can compute the y-coordinate associated with a queried x-coordinate using the basis module
 */

class Barycentric : public Interpolator
{

  /* ------------------------------------------------------------------------ */
  /* Methods                                                                   */
  /* ------------------------------------------------------------------------ */

public:
  //! Method which computes the y-coordinate associated with the queried x-coordinate based on coefficients and basis/
  DataPoint compute(double x) override;

  //! Fit all samples in the dataset.
  explicit Barycentric(RAMDataSet& data);

  //! Method which collects sample y-values in increasing x order
  void compute_coefficients() override;
    void write_coefficients(std::ostream& output) const override;

  /* ------------------------------------------------------------------------ */
  /* Members                                                                   */
  /* ------------------------------------------------------------------------ */

private:
  //! Dataset supplying the samples used for interpolation.
  DataSet& dataSet;
  //! Vector containing the basis function values which are weighted by their respective coefficients
  BarycentricBasis basis;

  //! Vector containing the coefficients which are used to weight each basis function
  std::vector<double> coefficients;

};

/* -------------------------------------------------------------------------- */
#endif //BARYCENTRICHEADERDEF
