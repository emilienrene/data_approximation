/// @file include/export/visualizer/visualizer.hh
#ifndef VISUALIZERHEADERDEF
#define VISUALIZERHEADERDEF
/* -------------------------------------------------------------------------- */
#include "export/export.hh"
#include "data_set/data_set.hh"

/// Plot the selected knots and the same evaluations that CSV export would produce.
class Visualizer : public Export
{

    /* ------------------------------------------------------------------------ */
    /* Methods                                                                  */
    /* ------------------------------------------------------------------------ */

public:
  /// Borrow the fit and its original knots for plotting.
  /// @param fit Borrowed interpolator for the curve.
  /// @param bounds Inclusive x range to display.
  /// @param step Positive x spacing between curve samples.
  /// @param knots Borrowed dataset supplying the original sample markers.
  Visualizer(Interpolator &fit, Interval bounds, double step, const DataSet &knots);

    /* ------------------------------------------------------------------------ */
    /* Methods                                                                  */
    /* ------------------------------------------------------------------------ */

protected:
  /// Emit original knots when drawKnots is true, otherwise emit fitted samples.
  void for_each_plot_point(bool drawKnots, const std::function<void(DataPoint)> &emit) const;

    /* ------------------------------------------------------------------------ */
    /* Members                                                                  */
    /* ------------------------------------------------------------------------ */

private:
  const DataSet &knots;
  Interval domain;
};

/* -------------------------------------------------------------------------- */
#endif // VISUALIZERHEADERDEF
