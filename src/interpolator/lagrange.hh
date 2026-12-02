#ifndef __LAGRANGE__HH__
#define __LAGRANGE__HH__

/* -------------------------------------------------------------------------- */
#include "../types/data_point.hh"
#include "interpolator.hh"
#include "../basis/lagrange_basis.hh"

#include <vector>

/**
  * The Lagrange Interpolator object can compute the y-coordinate associated with a queried x-coordinate using the basis module 
  */

class Lagrange: public Interpolator{

  /* ------------------------------------------------------------------------ */
  /* Methods                                                                  */
  /* ------------------------------------------------------------------------ */

public:

  //! Method which computes the y-coordinate associated with the queried x-coordinate based on coefficients and basis/
  DataPoint compute(double x);

  //! Constructor which initializes the coefficients member for a given queried x-coordinate
  explicit Lagrange(DataSet& data, double x);

  //! Store the y-values of the two samples surrounding the query
  void compute_coefficients(DataPoint leftBound, DataPoint rightBound);


  /* ------------------------------------------------------------------------ */
  /* Members                                                                  */
  /* ------------------------------------------------------------------------ */

private:

  //! Vector containing the basis function values which are weighted by their respective coefficients
  LagrangeBasis basis;

  //! Vector containing the coefficients which are used to weight each basis function
  std::vector<double> coefficients;

};

/* -------------------------------------------------------------------------- */
#endif //__LAGRANGE__HH__
