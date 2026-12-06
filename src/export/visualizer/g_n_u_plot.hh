#ifndef GNUPLOTHEADERDEF
#define GNUPLOTHEADERDEF
#include "visualizer.hh"

/// Render the fitted curve and selected samples as an SVG using gnuplot.
class GNUPlot final : public Visualizer {
public:
    using Visualizer::Visualizer;
    void write(std::ostream& output) const override;
};

#endif // GNUPLOTHEADERDEF
