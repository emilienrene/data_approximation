/// @file src/interpolator/tests/interpolator_test.cc
/* -------------------------------------------------------------------------- */
#include "interpolator/tests/interpolator_test.hh"

/* -------------------------------------------------------------------------- */

void InterpolatorTest::reference_and_dispatch() {
    static_assert(std::is_abstract<Interpolator>::value, "Interpolator must be abstract");
    bool destroyed = false;
    InterpolatorProbe probe(destroyed);
    Interpolator& base = probe;
    base.compute_coefficients();
    DataPoint value = base.compute(0.25);
    TestSupport::near(value.x(), 0.25);
    TestSupport::near(value.y(), 8);
}

/* -------------------------------------------------------------------------- */

void InterpolatorTest::virtual_destruction() {
    bool destroyed = false;
    Interpolator* base = new InterpolatorProbe(destroyed);
    delete base;
    assert(destroyed);
}

/* -------------------------------------------------------------------------- */

InterpolatorProbe::InterpolatorProbe(bool& destroyed)
    : destroyed(destroyed) {}

/* -------------------------------------------------------------------------- */

InterpolatorProbe::~InterpolatorProbe() { destroyed = true; }

/* -------------------------------------------------------------------------- */

void InterpolatorProbe::compute_coefficients() { value = 8; }

/* -------------------------------------------------------------------------- */

DataPoint EvaluationOnlyProbe::compute(double x) { return {x, 0}; }

/* -------------------------------------------------------------------------- */

DataPoint InterpolatorProbe::compute(double x) { return {x, value}; }

/* -------------------------------------------------------------------------- */

void EvaluationOnlyProbe::write_coefficients(std::ostream&) const {}

/* -------------------------------------------------------------------------- */

void InterpolatorProbe::write_coefficients(std::ostream&) const {}

/* -------------------------------------------------------------------------- */
