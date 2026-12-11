#include "export/export.hh"
#include <cmath>
#include <stdexcept>

Export::Export(Interpolator& interpolator, Interval bounds, double step)
    : interpolator(interpolator), bounds(bounds), step(step) {
    if (!std::isfinite(step) || step <= 0)
        throw std::invalid_argument("Sampling step must be finite and positive");
}

void Export::for_each_sample(const std::function<void(ScalarDataPoint)>& consume) const {
    auto evaluate = interpolator.ordered_evaluator(bounds.leftBound().x());
    for (double x = bounds.leftBound().x(); x < bounds.rightBound().x(); ) {
        consume(evaluate(x));
        double next = x + step;
        if (next == x) throw std::invalid_argument("Step too small to advance at this x");
        x = next;
    }
    consume(evaluate(bounds.rightBound().x()));
}

Export::~Export() = default;
