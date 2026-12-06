#ifndef GNUPLOTHEADERDEF
#define GNUPLOTHEADERDEF
#include "visualizer.hh"

class GNUPlot final : public Visualizer {
public:
    using Visualizer::Visualizer;
    void write(std::ostream& output) const override;
};

#endif // GNUPLOTHEADERDEF
