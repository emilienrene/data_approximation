#ifndef BARYCENTRICHEADERDEF
#define BARYCENTRICHEADERDEF

/* -------------------------------------------------------------------------- */
#include "../types/data_point.hh"
#include "interpolator.hh"
#include "../data_set/r_a_m_data_set.hh"
#include "../basis/barycentric_basis.hh"

#include <vector>
#include <memory>

/**
 * The Barycentric Interpolator object can compute the y-coordinate associated with a queried x-coordinate using the basis module
 */

template<std::size_t N = 1, std::size_t M = 1>
class Barycentric : public Interpolator<N, M>
{

  /* ------------------------------------------------------------------------ */
  /* Methods                                                                   */
  /* ------------------------------------------------------------------------ */

public:
  /// @copydoc Interpolator::compute
  DataPoint<N, M> compute(typename DataPoint<N, M>::Input x) override;

  /**
   * Fit the global interpolating polynomial through the supplied knots.
   *
   * @param data Borrowed RAM dataset that must outlive the interpolator.
   */
  explicit Barycentric(RAMDataSet<N, M>& data);

  //! Method which collects sample y-values in increasing x order
  void compute_coefficients() override;
    /// @copydoc Interpolator::write_coefficients
    void write_coefficients(std::ostream& output) const override;

  /* ------------------------------------------------------------------------ */
  /* Members                                                                   */
  /* ------------------------------------------------------------------------ */

private:
  //! Dataset supplying the samples used for interpolation.
  DataSet<N, M>& dataSet;
  //! Vector containing the basis function values which are weighted by their respective coefficients
  std::vector<std::pair<std::shared_ptr<RAMDataSet<>>, BarycentricBasis>> bases;

  //! Vector containing the coefficients which are used to weight each basis function
  std::vector<std::array<double, M>> coefficients;

};

/* -------------------------------------------------------------------------- */
#include "barycentric.cc"

#endif //BARYCENTRICHEADERDEF
