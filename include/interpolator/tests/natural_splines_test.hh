/// @file include/interpolator/tests/natural_splines_test.hh
#ifndef NATURALSPLINESTESTHEADERDEF
#define NATURALSPLINESTESTHEADERDEF
/* -------------------------------------------------------------------------- */
#include "tests/test_dataset.hh"
#include "tests/test_support.hh"
#include "interpolator/cubic_splines/cubic_splines.hh"

/**
 * Tests for cubic splines with natural boundary conditions, using valid dataset fixtures.
 */

class NaturalSplinesTest
{

    /* ------------------------------------------------------------------------ */
    /* Methods                                                                  */
    /* ------------------------------------------------------------------------ */

public:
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
  /// Check that queries outside the selected knot range throw.
  static void query_bounds();

};
/* -------------------------------------------------------------------------- */
#endif //NATURALSPLINESTESTHEADERDEF
