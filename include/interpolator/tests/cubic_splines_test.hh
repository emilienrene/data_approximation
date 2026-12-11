/// @file interpolator/tests/cubic_splines_test.hh
#ifndef CUBICSPLINESTESTHEADERDEF
#define CUBICSPLINESTESTHEADERDEF

/* -------------------------------------------------------------------------- */
#include "tests/test_dataset.hh"
#include "tests/test_support.hh"
#include "interpolator/cubic_splines/cubic_splines.hh"
#include <type_traits>

/**
 * Tests specific to CubicSplines, using valid dataset fixtures.
 */

class CubicSplinesTest
{

  /* ------------------------------------------------------------------------ */
  /* Methods                                                                  */
  /* ------------------------------------------------------------------------ */

public:
  //! Solve the shared system with nonzero second-derivative boundary conditions.
  static void boundary_dispatch_and_quadratic();

  //! Select the coefficient map entry matching the queried interval.
  static void nonzero_interval_origin();
  /// Check streamed fitting, boundary rules, and extrapolation.
  static void streaming();


  //! Refit the entire dataset, including the outer intervals.
  static void full_dataset();

  //! Reject a valid dataset that has too few samples for a spline.
  static void insufficient_samples();

  //! Match a hand-solved three-node natural spline.
  static void known_curve();

  //! Reduce to the straight line for two samples.
  static void two_point_line();

  //! Preserve an affine function across nonuniform intervals.
  static void nonuniform_affine();

  //! Check first and second derivative continuity and zero endpoint second derivatives.
  static void smoothness_and_natural_ends();
  /// Check endpoint-cubic extrapolation outside the selected knots.
  static void query_bounds();



};

/* -------------------------------------------------------------------------- */
#endif //CUBICSPLINESTESTHEADERDEF
