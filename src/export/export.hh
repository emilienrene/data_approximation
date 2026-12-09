/// @file src/export/export.hh
#ifndef EXPORTHEADERDEF
#define EXPORTHEADERDEF
/* -------------------------------------------------------------------------- */
#include "../interpolator/interpolator.hh"
#include "../types/interval.hh"
#include <functional>
#include <iosfwd>

/// Drives sampling while each output implementation consumes one point at a time.
class Export
{

    /* ------------------------------------------------------------------------ */
    /* Methods                                                                  */
    /* ------------------------------------------------------------------------ */

public:
    /// Borrow the fitted interpolator and define the output grid.
    /// @param interpolator Borrowed fit supplying sampled values.
    /// @param bounds Inclusive x range to sample.
    /// @param step Positive spacing between successive sample coordinates.
    Export(Interpolator& interpolator, Interval bounds, double step);
    /// Destroy the exporter through its base interface.
    virtual ~Export();
    /// Write the sampled result to the destination stream.
    /// @param[out] output Destination stream for the selected export format.
    virtual void write(std::ostream& output) const = 0;

    /* ------------------------------------------------------------------------ */
    /* Methods                                                                  */
    /* ------------------------------------------------------------------------ */

protected:
    /// Evaluate the fit on the grid, including the right endpoint.
    void for_each_sample(const std::function<void(DataPoint)>& consume) const;

    /* ------------------------------------------------------------------------ */
    /* Members                                                                  */
    /* ------------------------------------------------------------------------ */

private:
    /// Borrowed interpolator used when samples are requested.
    Interpolator& interpolator;
    /// Inclusive output sampling range.
    Interval bounds;
    /// Positive spacing between sampled output coordinates.
    double step;
};

/* -------------------------------------------------------------------------- */
#endif // EXPORTHEADERDEF
