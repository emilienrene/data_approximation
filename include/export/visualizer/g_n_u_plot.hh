/// @file include/export/visualizer/g_n_u_plot.hh
#ifndef GNUPLOTHEADERDEF
#define GNUPLOTHEADERDEF
/* -------------------------------------------------------------------------- */
#include "export/visualizer/visualizer.hh"

/// Render the fitted curve and selected samples as an SVG using gnuplot.
class GNUPlot final : public Visualizer
{

    /* ------------------------------------------------------------------------ */
    /* Methods                                                                  */
    /* ------------------------------------------------------------------------ */

public:
  using Visualizer::Visualizer;
  /// Render the sampled fit and selected knots as an SVG plot.
  /// @param[out] output Destination for the generated SVG.
  void write(std::ostream &output) const override;
};

/* -------------------------------------------------------------------------- */
#endif // GNUPLOTHEADERDEF
