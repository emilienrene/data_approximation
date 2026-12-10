#ifndef EXPORTHEADERDEF
#define EXPORTHEADERDEF
#include "../interpolator/interpolator.hh"
#include "../types/interval.hh"
#include <functional>
#include <iosfwd>

/// Drives sampling while each output implementation consumes one point at a time.
class Export {
public:
    /**
     * Borrow the fitted interpolator and define the output grid.
     *
     * @param interpolator Borrowed fit supplying sampled values.
     * @param bounds Inclusive x range to sample.
     * @param step Positive spacing between successive sample coordinates.
     */
    Export(Interpolator<>& interpolator, Interval<> bounds, double step);
    /// Destroy the exporter through its base interface.
    virtual ~Export();
    /**
     * Write the sampled result to the destination stream.
     *
     * @param[out] output Destination stream for the selected export format.
     */
    virtual void write(std::ostream& output) const = 0;
protected:
    /// Evaluate the fit on the grid, including the right endpoint.
    void for_each_sample(const std::function<void(ScalarDataPoint)>& consume) const;
private:
    Interpolator<>& interpolator;
    Interval<> bounds;
    double step;
};

#endif // EXPORTHEADERDEF
