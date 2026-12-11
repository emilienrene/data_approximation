/// @file interpolator/tests/interpolator_test.hh
#ifndef INTERPOLATORTESTHEADERDEF
#define INTERPOLATORTESTHEADERDEF

/* -------------------------------------------------------------------------- */
#include "tests/test_dataset.hh"
#include "tests/test_support.hh"
#include "interpolator/interpolator.hh"
#include <type_traits>

/**
 * Tests specific to Interpolator, using valid dataset fixtures.
 */

/**
 * Test-only specialization exposing the parent behavior under test.
 */

class EvaluationOnlyProbe : public Interpolator<>
{
public:
    /**
     * Provide an empty coefficient export for the test probe.
     *
     * @param output Destination stream supplied by the caller.
     */
    void write_coefficients(std::ostream& output) const override;
    /**
     * Evaluate the test probe.
     *
     * @param x Query coordinate.
     * @return The query coordinate paired with zero.
     */
    ScalarDataPoint compute(double x) override;
};

static_assert(std::is_abstract_v<EvaluationOnlyProbe>,
              "An interpolator must implement compute_coefficients");

/// Minimal interpolator for checking interface dispatch and destruction.
class InterpolatorProbe : public Interpolator<>
{

  /* ------------------------------------------------------------------------ */
  /* Methods                                                                  */
  /* ------------------------------------------------------------------------ */

public:
    /**
     * Construct a probe for dispatch and lifetime tests.
     *
     * @param[out] destroyed Flag set on destruction.
     */
    explicit InterpolatorProbe(bool& destroyed);
    /// Set the destruction flag.
    ~InterpolatorProbe() override;
    /// Set the probe ordinate to eight for the dispatch test.
    void compute_coefficients() override;
    /**
     * Provide an empty coefficient export for the test probe.
     *
     * @param output Destination stream supplied by the caller.
     */
    void write_coefficients(std::ostream& output) const override;
    /**
     * Evaluate the test probe.
     *
     * @param x Query coordinate.
     * @return The query coordinate paired with the stored test value.
     */
    ScalarDataPoint compute(double x) override;

  /* ------------------------------------------------------------------------ */
  /* Members                                                                  */
  /* ------------------------------------------------------------------------ */

private:
    /// Borrowed flag set by the test probe destructor.
    bool& destroyed;
    /// Fixed value returned by the test probe.
    double value{};
};

/// Tests for interpolator interface dispatch and virtual destruction.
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
