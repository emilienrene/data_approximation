#ifndef INTERPOLATORTESTHEADERDEF
#define INTERPOLATORTESTHEADERDEF

/* -------------------------------------------------------------------------- */
#include "../../tests/test_dataset.hh"
#include "../../tests/test_support.hh"
#include "../interpolator.hh"
#include <type_traits>

/**
 * Tests specific to Interpolator, using valid dataset fixtures.
 */

/**
 * Test-only specialization exposing the parent behavior under test.
 */

class EvaluationOnlyProbe : public Interpolator
{
public:
    DataPoint compute(double x) override { return {x, 0}; }
};

static_assert(std::is_abstract_v<EvaluationOnlyProbe>,
              "An interpolator must implement compute_coefficients");

class InterpolatorProbe : public Interpolator
{

  /* ------------------------------------------------------------------------ */
  /* Methods                                                                  */
  /* ------------------------------------------------------------------------ */

public:
    explicit InterpolatorProbe(bool& destroyed) : destroyed(destroyed) {}
    ~InterpolatorProbe() override { destroyed = true; }
    void compute_coefficients() override { value = 8; }
    DataPoint compute(double x) override { return {x, value}; }

  /* ------------------------------------------------------------------------ */
  /* Members                                                                  */
  /* ------------------------------------------------------------------------ */

private:
    bool& destroyed;
    double value{};
};

class InterpolatorTest
{

  /* ------------------------------------------------------------------------ */
  /* Methods                                                                  */
  /* ------------------------------------------------------------------------ */

public:
  //! Fit and evaluate through the abstract parent interface.
  static void reference_and_dispatch()
  {
      static_assert(std::is_abstract<Interpolator>::value, "Interpolator must be abstract");
      bool destroyed = false;
      InterpolatorProbe probe(destroyed);
      Interpolator& base = probe;
      base.compute_coefficients();
      DataPoint value = base.compute(0.25);
      TestSupport::near(value.x, 0.25);
      TestSupport::near(value.y, 8);
  }

  //! Invoke the child destructor when destroying through the parent.
  static void virtual_destruction()
  {
      bool destroyed = false;
      Interpolator* base = new InterpolatorProbe(destroyed);
      delete base;
      assert(destroyed);
  }
};

/* -------------------------------------------------------------------------- */
#endif //INTERPOLATORTESTHEADERDEF
