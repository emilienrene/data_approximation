#include "interpolator/interpolator.hh"

Interpolator::~Interpolator() = default;

std::function<ScalarDataPoint(double)> Interpolator::ordered_evaluator(double) {
    return [this](double x) { return compute(x); };
}
