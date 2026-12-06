#include "pipeline.hh"
#include "export/dump.hh"
#include "export/visualizer/g_n_u_plot.hh"
#include "interpolator/barycentric.hh"
#include "interpolator/lagrange.hh"
#include "interpolator/cubic_splines/second_order_derivative_ends.hh"
#include <iostream>
#include <stdexcept>
#include <utility>

Pipeline::Pipeline(std::filesystem::path input, PipelineOptions options)
    : input(std::move(input)), options(options) {}

void Pipeline::execute() const { execute(std::cout); }

void Pipeline::execute(std::ostream& output) const {
    DataLoader broker(input, options.capacity, options.format);
    const bool spline = options.method == Method::natural || options.method == Method::clamped;
    std::unique_ptr<DataSet> data;
    std::unique_ptr<Interpolator> fit;
    Interval bounds;
    if (spline) {
        data = broker.get_spline_data(options.range, options.chunkIntervals);
        bounds = data->get_bounds();
        if (options.method == Method::natural)
            fit = std::make_unique<SecondOrderDerivativeEnds>(*data, options.chunkIntervals);
        else
            fit = std::make_unique<CubicSplines>(*data, options.chunkIntervals);
    } else {
        auto ram = broker.get_data(options.range);
        bounds = ram->get_bounds();
        if (options.method == Method::lagrange)
            fit = std::make_unique<Lagrange>(*ram);
        else
            fit = std::make_unique<Barycentric>(*ram);
        data = std::move(ram);
    }
    if (options.query) {
        double x = *options.query;
        if (!(bounds.leftBound.x <= x && x <= bounds.rightBound.x))
            throw std::out_of_range("Query outside selected knots");
        bounds = {{x, 0}, {x, 0}};
    }
    std::unique_ptr<Export> exporter;
    if (options.outputFormat == OutputFormat::svg) exporter = std::make_unique<GNUPlot>(*fit, bounds, options.step, *data);
    else exporter = std::make_unique<Dump>(*fit, bounds, options.step);
    exporter->write(output);
}
