#include "pipeline.hh"
#include "export/dump.hh"
#include "export/visualizer/g_n_u_plot.hh"
#include "interpolator/barycentric.hh"
#include "interpolator/lagrange.hh"
#include "interpolator/cubic_splines/second_order_derivative_ends.hh"
#include "streamable/temporary_directory.hh"
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <utility>

Pipeline::Pipeline(std::filesystem::path input, PipelineOptions options)
    : input(std::move(input)), options(options) {}

std::filesystem::path default_output_file(const std::filesystem::path& input, OutputFormat format) {
    auto base = input.parent_path() / input.stem();
    if (format == OutputFormat::svg) return base += ".svg";
    if (format == OutputFormat::coefficients) return base += ".coefficients.csv";
    return base += ".values.csv";
}

void Pipeline::execute() const {
    if (options.outputFile.empty() && options.outputFormat == OutputFormat::csv) {
        execute(std::cout);
        return;
    }
    auto path = options.outputFile.empty() ? default_output_file(input, options.outputFormat) : options.outputFile;
    if (std::filesystem::exists(path) && std::filesystem::equivalent(input, path))
        throw std::invalid_argument("Output file must differ from the input file");
    auto work = scratch_files::create_directory(std::filesystem::absolute(path).parent_path());
    auto temporary = *work / "output";
    std::ofstream output;
    output.exceptions(std::ios::failbit | std::ios::badbit);
    output.open(temporary, std::ios::binary);
    execute(output);
    output.close();
    std::filesystem::rename(temporary, path);
    std::cerr << "Saved " << path << '\n';
}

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
    if (options.outputFormat == OutputFormat::coefficients) {
        Dump::write_coefficients(*fit, output);
        return;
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
