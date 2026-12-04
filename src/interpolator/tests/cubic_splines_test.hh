#ifndef __CUBICSPLINESTEST__HH__
#define __CUBICSPLINESTEST__HH__

/* -------------------------------------------------------------------------- */
#include "../../tests/test_dataset.hh"
#include "../../tests/test_support.hh"
#include "../cubic_splines/cubic_splines.hh"
#include <type_traits>

/**
 * Tests specific to CubicSplines, using valid dataset fixtures.
 */

/**
 * Test-only specialization exposing the parent behavior under test.
 */

class QuadraticSplineProbe : public CubicSplines
{

  /* ------------------------------------------------------------------------ */
  /* Methods                                                                  */
  /* ------------------------------------------------------------------------ */

public:
    QuadraticSplineProbe(DataSet& data, DataPoint left, DataPoint right)
        : CubicSplines(data, left, right)
    {
        compute_coefficients(left, right);
    }
protected:
    void apply_boundary_conditions(std::vector<double>& lower,
        std::vector<double>& diagonal, std::vector<double>& upper,
        std::vector<double>& rhs) override
    {
        diagonal.front() = diagonal.back() = 1.0;
        upper.front() = lower.back() = 0.0;
        rhs.front() = rhs.back() = 2.0;
    }
};

class CubicSplinesTest
{

  /* ------------------------------------------------------------------------ */
  /* Methods                                                                  */
  /* ------------------------------------------------------------------------ */

public:
  //! Solve the shared system with nonzero second-derivative boundary conditions.
  static void boundary_dispatch_and_quadratic()
  {
      static_assert(std::is_abstract<CubicSplines>::value, "CubicSplines must be abstract");
      TestDataSet data{{0, 0}, {1, 1}, {3, 9}, {4, 16}};
      QuadraticSplineProbe spline(data, data.get_point(0), data.get_point(3));
      for (double x : {0.0, 0.5, 1.0, 2.0, 3.0, 3.5, 4.0}) {
          DataPoint value = spline.compute(x);
          TestSupport::near(value.x, x);
          TestSupport::near(value.y, x*x);
      }
  }

  //! Select the coefficient map entry matching the queried interval.
  static void nonzero_interval_origin()
  {
      TestDataSet data{{2, 4}, {3, 9}, {6, 36}};
      QuadraticSplineProbe spline(data, data.get_point(0), data.get_point(2));
      TestSupport::near(spline.compute(5).y, 25);
      TestSupport::near(spline.compute(2.5).y, 6.25);
      TestSupport::near(spline.compute(6).y, 36);
  }
};

/* -------------------------------------------------------------------------- */
#endif //__CUBICSPLINESTEST__HH__
