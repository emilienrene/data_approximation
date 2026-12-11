/// @file include/pipeline.hh
#ifndef PIPELINEHEADERDEF
#define PIPELINEHEADERDEF
/* -------------------------------------------------------------------------- */
#include "data_loader.hh"
#include <iosfwd>
#include <limits>
#include <optional>

/// Interpolation method used to fit the selected knots.
enum class Method { natural, clamped, not_a_knot, lagrange, barycentric };

/// Storage policy for selected spline knots and the fitting algorithm.
enum class StorageMode { automatic, ram, disk };

/// Product written by the pipeline.
enum class OutputFormat { csv, svg, coefficients };

/// Inputs controlling selection, fitting and export for one pipeline run.
struct PipelineOptions
{
    /// Choose sampled values, a plot, or fitted coefficients.
    OutputFormat outputFormat = OutputFormat::csv;
    /// Destination path. An empty path selects the default for the output format.
    std::filesystem::path outputFile;
    /// Algorithm used to construct the interpolant.
    Method method = Method::natural;
    /// Automatic capacity selection, explicitly in-memory fitting, or disk-backed fitting.
    StorageMode storage = StorageMode::automatic;
    /// Input syntax, inferred from the file extension by default.
    PointFormat format = PointFormat::automatic;
    /// Maximum number of knots in a sorting run or an in-memory dataset.
    std::size_t capacity = 65536;
    /// Maximum intervals per block during a disk-backed spline fit.
    std::size_t chunkIntervals = 4096;
    /// Inclusive x bounds for selecting input knots.
    Interval range{{std::numeric_limits<double>::lowest(), 0},
                   { std::numeric_limits<double>::max(), 0}};
    /// When set, sample at this single x coordinate.
    std::optional<double> query;
    /// Optional output interval within the fitted domain, independent of the knot selection.
    std::optional<Interval> queryRange;
    /// Positive spacing between output samples on the fitted domain.
    double step = 1.0;
};

/// Derive the output filename from the input stem and output format.
/// @param input Source file whose directory and stem name the result.
/// @param format Output format determining the suffix.
/// @return Suggested path for the output file.
std::filesystem::path default_output_file(const std::filesystem::path& input, OutputFormat format);

/// Choose the disk solver only when a disk fit spans more than one chunk.
/// @param storage Requested policy; automatic inspects the dataset type.
/// @param data Selected knots, borrowed for the decision.
/// @param chunkIntervals Positive interval capacity of one chunk.
/// @return True when the pipeline must construct StreamableCubicSplines.
bool use_streaming_spline(StorageMode storage, const DataSet& data, std::size_t chunkIntervals);

/// Load the selected samples, fit an interpolator and export the result.
class Pipeline
{

    /* ------------------------------------------------------------------------ */
    /* Methods                                                                  */
    /* ------------------------------------------------------------------------ */

public:
    /// Store the input path and options for execution.
    /// @param input Path to the sample file.
    /// @param options Selection, fit and export settings copied into the pipeline.
    explicit Pipeline(std::filesystem::path input, PipelineOptions options = {});
    /// Run the pipeline and send its output to the supplied stream.
    /// @param[out] output Stream receiving the selected export.
    void execute(std::ostream& output) const;
    /// Run the pipeline using the configured destination or standard output.
    void execute() const;

    /* ------------------------------------------------------------------------ */
    /* Methods                                                                  */
    /* ------------------------------------------------------------------------ */

private:
    /// Execute with an already prepared loader, preserving its selected storage policy.
    /// @param[out] output Destination stream for values, coefficients or SVG.
    /// @param broker Loader owning the sorted sample file used by this execution.
    void execute(std::ostream& output, const DataLoader& broker) const;
    /* ------------------------------------------------------------------------ */
    /* Members                                                                  */
    /* ------------------------------------------------------------------------ */

    /// Source file retained for subsequent executions.
    std::filesystem::path input;
    /// Selection, storage, interpolation and output configuration.
    PipelineOptions options;
};

/* -------------------------------------------------------------------------- */
#endif // PIPELINEHEADERDEF
