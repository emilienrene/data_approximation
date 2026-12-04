#ifndef __G_N_U_PLOT__HH__
#define __G_N_U_PLOT__HH__

/* -------------------------------------------------------------------------- */
#include "visualizer.hh"

/**
 * Display the shared interpolated dataset using Gnuplot.
 */

class GNUPlot : public Visualizer
{

  /* ------------------------------------------------------------------------ */
  /* Methods                                                                  */
  /* ------------------------------------------------------------------------ */

public:
  //! Inherit the constructor which prepares the interpolated dataset.
  using Visualizer::Visualizer;

  //! Display a connected curve and throw if Gnuplot cannot complete the plot.
  void plot() override;
};

/* -------------------------------------------------------------------------- */
#endif //__G_N_U_PLOT__HH__
