#ifndef VISUALIZERHEADERDEF
#define VISUALIZERHEADERDEF
#include "../export.hh"
#include "../../data_set/data_set.hh"

/// Plot the selected knots and the same evaluations that CSV export would produce.
class Visualizer : public Export {
public:
    /// Borrow the fit and its original knots for plotting.
    Visualizer(Interpolator& fit, Interval bounds, double step, const DataSet& knots);
protected:
    /// Emit original knots when drawKnots is true, otherwise emit fitted samples.
    void for_each_plot_point(bool drawKnots, const std::function<void(DataPoint)>& emit) const;
private:
    const DataSet& knots;
    Interval domain;
};

#endif // VISUALIZERHEADERDEF
