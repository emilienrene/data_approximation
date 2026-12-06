#ifndef NATURALSPLINESTESTHEADERDEF
#define NATURALSPLINESTESTHEADERDEF

/* -------------------------------------------------------------------------- */
#include "../../tests/test_dataset.hh"
#include "../../tests/test_support.hh"
#include "../cubic_splines/natural_splines.hh"

/**
 * Tests specific to NaturalSplines, using valid dataset fixtures.
 */

class NaturalSplinesTest
{

  /* ------------------------------------------------------------------------ */
  /* Methods                                                                  */
  /* ------------------------------------------------------------------------ */

public:
  //! Refit the entire dataset, including the outer intervals.
  static void full_dataset()
  {
      TestDataSet data{{-1, 100}, {0, 0}, {1, 1}, {2, 0}, {3, 100}};
      NaturalSplines spline(data);
      spline.compute_coefficients();
      for (std::size_t i = 0; i < data.size(); ++i) {
          auto point = data.get_point(i);
          TestSupport::near(spline.compute(point.x).y, point.y);
      }
  }

  //! Reject a valid dataset that has too few samples for a spline.
  static void insufficient_samples()
  {
      TestDataSet data{{0, 1}};
      bool caught = false;
      try {
          NaturalSplines spline(data);
      } catch (const std::invalid_argument&) {
          caught = true;
      }
      assert(caught);
  }

  //! Match a hand-solved three-node natural spline.
  static void known_curve()
  {
      TestDataSet data{{0, 0}, {1, 1}, {2, 0}};
      NaturalSplines spline(data);
      TestSupport::near(spline.compute(0).y, 0);
      TestSupport::near(spline.compute(1).y, 1);
      TestSupport::near(spline.compute(2).y, 0);
      TestSupport::near(spline.compute(0.5).y, 0.6875);
      TestSupport::near(spline.compute(1.5).y, 0.6875);
  }

  //! Reduce to the straight line for two samples.
  static void two_point_line()
  {
      TestDataSet data{{2, 5}, {6, 13}};
      NaturalSplines spline(data);
      for (double x : {2.0, 3.0, 5.0, 6.0}) {
          TestSupport::near(spline.compute(x).y, 2*x + 1);
      }
  }

  //! Preserve an affine function across nonuniform intervals.
  static void nonuniform_affine()
  {
      TestDataSet data{{0, 1}, {0.5, 2}, {2, 5}, {5, 11}};
      NaturalSplines spline(data);
      for (double x : {0.0, 0.25, 0.5, 1.5, 2.0, 4.0, 5.0}) {
          TestSupport::near(spline.compute(x).y, 2*x + 1);
      }
  }

  //! Check first and second derivative continuity and zero endpoint second derivatives.
  static void smoothness_and_natural_ends()
  {
      TestDataSet data{{0, 0}, {1, 1}, {2, 0}};
      NaturalSplines spline(data);
      auto f = [&](double x) { return spline.compute(x).y; };
      const double e = 1e-3;
      double left_first = (3*f(1) - 4*f(1-e) + f(1-2*e)) / (2*e);
      double right_first = (-3*f(1) + 4*f(1+e) - f(1+2*e)) / (2*e);
      TestSupport::near(left_first, right_first, 3e-6);
      double left_second = (2*f(1) - 5*f(1-e) + 4*f(1-2*e) - f(1-3*e)) / (e*e);
      double right_second = (2*f(1) - 5*f(1+e) + 4*f(1+2*e) - f(1+3*e)) / (e*e);
      TestSupport::near(left_second, right_second, 1e-7);
      TestSupport::near(left_second, -3, 1e-7);
      double first_end = (2*f(0) - 5*f(e) + 4*f(2*e) - f(3*e)) / (e*e);
      double last_end = (2*f(2) - 5*f(2-e) + 4*f(2-2*e) - f(2-3*e)) / (e*e);
      TestSupport::near(first_end, 0, 1e-7);
      TestSupport::near(last_end, 0, 1e-7);
  }
  static void query_bounds()
  {
      TestDataSet data{{0, 0}, {1, 1}, {2, 0}};
      NaturalSplines spline(data);
      for (double x : {-0.5, 2.5}) {
          bool caught = false;
          try {
              spline.compute(x);
          } catch (const std::out_of_range&) {
              caught = true;
          }
          assert(caught);
      }
      TestSupport::near(spline.compute(0.5).y, 0.6875);
  }


};

/* -------------------------------------------------------------------------- */
#endif //NATURALSPLINESTESTHEADERDEF
