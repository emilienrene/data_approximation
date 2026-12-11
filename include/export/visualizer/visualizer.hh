/// @file export/visualizer/visualizer.hh
#ifndef VISUALIZERHEADERDEF
#define VISUALIZERHEADERDEF
#include "export/export.hh"
#include "data_set/data_set.hh"

/// Plot the selected knots and the same evaluations that CSV export would produce.
class Visualizer : public Export
{
public:
  /**
   * Borrow the fit and its original knots for plotting.
   *
   * @param fit Borrowed interpolator for the curve.
   * @param bounds Inclusive x range to display.
   * @param step Positive x spacing between curve samples.
   * @param knots Borrowed dataset supplying the original sample markers.
   */
  Visualizer(Interpolator<> &fit, Interval<> bounds, double step, const DataSet<> &knots);

protected:
  /// Emit original knots when drawKnots is true, otherwise emit fitted samples.
  /// @param drawKnots Select original knots instead of fitted curve samples.
  /// @param emit Callback receiving the points retained for display.
  /// @param selection Optional curve segment within the displayed range.
  void for_each_plot_point(bool drawKnots, const std::function<void(ScalarDataPoint)> &emit,
                           std::optional<Interval<>> selection = std::nullopt) const;

  /// Borrowed original knots defining the fitted domain and sample markers.
  const DataSet<> &knots;
  /// Requested display range, including any extrapolation.
  Interval<> domain;
};

#endif // VISUALIZERHEADERDEF
