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
    void write_coefficients(std::ostream&) const override;
    DataPoint compute(double x) override;
};

static_assert(std::is_abstract_v<EvaluationOnlyProbe>,
              "An interpolator must implement compute_coefficients");

class InterpolatorProbe : public Interpolator
{

  /* ------------------------------------------------------------------------ */
  /* Methods                                                                  */
  /* ------------------------------------------------------------------------ */

public:
    explicit InterpolatorProbe(bool& destroyed);
    ~InterpolatorProbe() override;
    void compute_coefficients() override;
    void write_coefficients(std::ostream&) const override;
    DataPoint compute(double x) override;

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
  static void reference_and_dispatch();

  //! Invoke the child destructor when destroying through the parent.
  static void virtual_destruction();
};

/* -------------------------------------------------------------------------- */
#endif //INTERPOLATORTESTHEADERDEF
