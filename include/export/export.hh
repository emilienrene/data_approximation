/// @file export/export.hh
#ifndef EXPORTHEADERDEF
#define EXPORTHEADERDEF
#include "interpolator/interpolator.hh"
#include "types/interval.hh"
#include <functional>
#include <iosfwd>
#include <optional>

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
    /// @param consume Callback receiving each evaluated point.
    /// @param selection Optional subrange used when splitting a plot at the fitted endpoints.
    void for_each_sample(const std::function<void(ScalarDataPoint)>& consume,
                         std::optional<Interval<>> selection = std::nullopt) const;
private:
    /// Borrowed fit evaluated during export.
    Interpolator<>& interpolator;
    /// Inclusive output sampling range.
    Interval<> bounds;
    /// Positive spacing between output samples.
    double step;
};

#endif // EXPORTHEADERDEF
