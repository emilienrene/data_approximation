/// @file pipeline.hh
#ifndef PIPELINEHEADERDEF
#define PIPELINEHEADERDEF
#include "data_loader.hh"
#include <iosfwd>
#include <limits>
#include <optional>

/// Interpolation method used to fit the selected knots.
enum class StorageMode { automatic, ram, disk };

/// Interpolation method selected for the fit.
enum class Method { natural, clamped, not_a_knot, lagrange, barycentric };

/// Product written by the pipeline.
enum class OutputFormat { csv, svg, coefficients };

/// Inputs controlling selection, fitting and export for one pipeline run.
struct PipelineOptions {
    /// Choose sampled values, a plot, or fitted coefficients.
    OutputFormat outputFormat = OutputFormat::csv;
    /// Destination path. An empty path selects the default for the output format.
    std::filesystem::path outputFile;
    /// Algorithm used to construct the interpolant.
    Method method = Method::natural;
    /// Input syntax, inferred from the file extension by default.
    PointFormat format = PointFormat::automatic;
    /// Maximum number of knots in a sorting run or an in-memory dataset.
    std::size_t capacity = 65536;
    /// Maximum intervals per block during a disk-backed spline fit.
    std::size_t chunkIntervals = 4096;
    /// Inclusive x bounds for selecting input knots.
    Interval<> range{{std::numeric_limits<double>::lowest(), 0},
                   { std::numeric_limits<double>::max(), 0}};
    /// When set, sample at this single x coordinate.
    std::optional<double> query;
    /// Optional output range; plots allow extrapolation and default to the full input domain.
    /// CSV output defaults to the fitted domain and rejects extrapolation.
    std::optional<Interval<>> queryRange;
    /// Storage backend for spline knots.
    StorageMode storage = StorageMode::automatic;
    /// Positive spacing between output samples on the fitted domain.
    double step = 1.0;
};

/**
 * Derive the output filename from the input stem and output format.
 *
 * @param input Source file whose directory and stem name the result.
 * @param format Output format determining the suffix.
 * @return Suggested path for the output file.
 */
std::filesystem::path default_output_file(const std::filesystem::path& input, OutputFormat format);

/// Load the selected samples, fit an interpolator and export the result.
class Pipeline {
public:
    /**
     * Store the input path and options for execution.
     *
     * @param input Path to the sample file.
     * @param options Selection, fit and export settings copied into the pipeline.
     */
    explicit Pipeline(std::filesystem::path input, PipelineOptions options = {});
    /**
     * Load, fit and export to a caller-provided stream.
     * The caller retains ownership of the stream. An export failure can
     * leave a partial result in it.
     *
     * @param[out] output Stream receiving the selected export.
     */
    void execute(std::ostream& output) const;
    /**
     * Run the pipeline using the configured destination or standard output.
     * Named exports replace the destination after a successful write and
     * close. Successful preprocessing publishes a separate sorted binary file.
     */
    void execute() const;
private:
    /// Fit and export using an already prepared loader.
    /// @param output Destination stream.
    /// @param broker Loader owning the sorted input path.
    void execute(std::ostream& output, const DataLoader& broker) const;
    /// Source file path for the pipeline.
    std::filesystem::path input;
    /// Selection, fitting, and export settings for this run.
    PipelineOptions options;
};

#endif // PIPELINEHEADERDEF
