#ifndef EXPORTHEADERDEF
#define EXPORTHEADERDEF
#include "../interpolator/interpolator.hh"
#include "../types/interval.hh"
#include <functional>
#include <iosfwd>

// Drives sampling while each output implementation consumes one point at a time.
class Export {
public:
    Export(Interpolator& interpolator, Interval bounds, double step);
    virtual ~Export() = default;
    virtual void write(std::ostream& output) const = 0;
protected:
    void for_each_sample(const std::function<void(DataPoint)>& consume) const;
private:
    Interpolator& interpolator;
    Interval bounds;
    double step;
};

#endif // EXPORTHEADERDEF
