#ifndef EXPORTHEADERDEF
#define EXPORTHEADERDEF
#include "../interpolator/interpolator.hh"
#include "../types/interval.hh"
#include <functional>
#include <iosfwd>

/// Drives sampling while each output implementation consumes one point at a time.
class Export {
public:
    /// Borrow the fitted interpolator and define the output grid.
    Export(Interpolator& interpolator, Interval bounds, double step);
    virtual ~Export() = default;
    /// Write the sampled result to the destination stream.
    virtual void write(std::ostream& output) const = 0;
protected:
    /// Evaluate the fit on the grid, including the right endpoint.
    void for_each_sample(const std::function<void(DataPoint)>& consume) const;
private:
    Interpolator& interpolator;
    Interval bounds;
    double step;
};

#endif // EXPORTHEADERDEF
