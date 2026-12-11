#include "export/export.hh"
#include <cmath>
#include <stdexcept>

Export::Export(Interpolator<>& interpolator, Interval<> bounds, double step)
    : interpolator(interpolator), bounds(bounds), step(step) {
    if (!std::isfinite(step) || step <= 0)
        throw std::invalid_argument("Sampling step must be finite and positive");
}

void Export::for_each_sample(const std::function<void(ScalarDataPoint)>& consume,
                             std::optional<Interval<>> selection) const {
    const auto range = selection.value_or(bounds);
    auto evaluate = interpolator.ordered_evaluator(range.leftBound().x());
    for (double x = range.leftBound().x(); x < range.rightBound().x(); ) {
        consume(evaluate(x));
        double next = x + step;
        if (next == x) throw std::invalid_argument("Step too small to advance at this x");
        x = next;
    }
    consume(evaluate(range.rightBound().x()));
}

Export::~Export() = default;
