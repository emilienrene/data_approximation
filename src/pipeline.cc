#include "data_set/disk_data_set.hh"
#include "pipeline.hh"
#include "export/dump.hh"
#include "export/visualizer/g_n_u_plot.hh"
#include "interpolator/barycentric.hh"
#include "interpolator/lagrange.hh"
#include "interpolator/cubic_splines/cubic_splines.hh"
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

static bool is_sorted_sidecar(const std::filesystem::path& input, const std::filesystem::path& output) {
    const auto prefix = input.filename().string() + ".sorted";
    const auto filename = output.filename().string();
    if (filename.compare(0, prefix.size(), prefix) != 0)
        return false;
    const auto suffix = filename.substr(prefix.size());
    const auto extension = suffix.rfind(".bin");
    const bool sidecarSuffix = suffix == ".bin" ||
        (extension > 1 && extension != std::string::npos && extension + 4 == suffix.size() &&
         suffix.front() == '.' && suffix.find_first_not_of("0123456789", 1) == extension);
    return sidecarSuffix &&
        std::filesystem::weakly_canonical(std::filesystem::absolute(input).parent_path()) ==
        std::filesystem::weakly_canonical(std::filesystem::absolute(output).parent_path());
}

void Pipeline::execute() const {
    if (options.outputFile.empty() && options.outputFormat == OutputFormat::csv) {
        execute(std::cout);
        return;
    }
    auto path = options.outputFile.empty() ? default_output_file(input, options.outputFormat) : options.outputFile;
    if (std::filesystem::exists(path) && std::filesystem::equivalent(input, path))
        throw std::invalid_argument("Output file must differ from the input file");
    if (is_sorted_sidecar(input, path))
        throw std::invalid_argument("Output file conflicts with a sorted binary sidecar");
    auto work = scratch_files::create_directory(std::filesystem::absolute(path).parent_path());
    auto temporary = *work / "output";
    std::ofstream output;
    output.exceptions(std::ios::failbit | std::ios::badbit);
    output.open(temporary, std::ios::binary);
    DataLoader broker(input, options.capacity, options.format);
    if (std::filesystem::exists(path) && std::filesystem::equivalent(broker.binary_path(), path))
        throw std::invalid_argument("Output file conflicts with a sorted binary sidecar");
    execute(output, broker);
    output.close();
    std::filesystem::rename(temporary, path);
    std::cerr << "Saved " << path << '\n';
}

void Pipeline::execute(std::ostream& output) const {
    DataLoader broker(input, options.capacity, options.format);
    execute(output, broker);
}

void Pipeline::execute(std::ostream& output, const DataLoader& broker) const {
    if (options.query && options.queryRange)
        throw std::invalid_argument("Choose a single query or an output interval");
    if (options.outputFormat == OutputFormat::coefficients && (options.query || options.queryRange))
        throw std::invalid_argument("Sampling options apply only to values or SVG output");
    const bool spline = options.method == Method::natural || options.method == Method::clamped ||
                        options.method == Method::not_a_knot;
    std::unique_ptr<DataSet<>> data;
    std::unique_ptr<Interpolator<>> fit;
    if (spline) {
        if (options.storage == StorageMode::disk)
            data = std::make_unique<DiskDataSet<>>(broker.binary_path().string(), options.range, options.chunkIntervals);
        else if (options.storage == StorageMode::ram)
            data = broker.get_data(options.range);
        else data = broker.get_spline_data(options.range, options.chunkIntervals);
        using Conditions = CubicSplines::BoundaryConditions;
        auto boundaries = options.method == Method::natural ? Conditions::natural()
                        : options.method == Method::not_a_knot ? Conditions::not_a_knot()
                        : Conditions::clamped();
        fit = std::make_unique<CubicSplines>(*data, std::move(boundaries), options.chunkIntervals);
    } else {
        if (options.storage == StorageMode::disk) throw std::invalid_argument("Disk storage is supported only for cubic splines");
        auto ram = broker.get_data(options.range);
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
    Interval<> bounds = data->get_bounds();
    auto queryRange = options.queryRange;
    if (options.outputFormat == OutputFormat::svg && !options.query && !queryRange) {
        DiskDataSet<> original(broker.binary_path().string(), PipelineOptions{}.range);
        queryRange = original.get_bounds();
    }
    if (queryRange) {
        const auto& requested = *queryRange;
        if (requested.leftBound().x() < bounds.leftBound().x() || requested.rightBound().x() > bounds.rightBound().x()) {
            if (options.outputFormat != OutputFormat::svg)
                throw std::out_of_range("Output interval outside selected knots");
            std::cerr << "Warning: requested plot range [" << requested.leftBound().x() << ", "
                      << requested.rightBound().x() << "] exceeds the interpolator's domain. "
                      << "Values outside [" << bounds.leftBound().x() << ", "
                      << bounds.rightBound().x() << "] will be extrapolated and shown in orange.\n";
        }
        bounds = requested;
    }
    if (options.query) {
        double x = *options.query;
        if (!(bounds.leftBound().x() <= x && x <= bounds.rightBound().x())) {
            if (options.outputFormat != OutputFormat::svg)
                throw std::out_of_range("Query outside selected knots");
            std::cerr << "Warning: plot query " << x << " is outside the interpolator's domain ["
                      << bounds.leftBound().x() << ", " << bounds.rightBound().x()
                      << "]. Its value will be extrapolated and shown in orange.\n";
        }
        bounds = {{x, 0}, {x, 0}};
    }
    std::unique_ptr<Export> exporter;
    if (options.outputFormat == OutputFormat::svg) exporter = std::make_unique<GNUPlot>(*fit, bounds, options.step, *data);
    else exporter = std::make_unique<Dump>(*fit, bounds, options.step);
    exporter->write(output);
}
