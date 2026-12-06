#ifndef PIPELINEHEADERDEF
#define PIPELINEHEADERDEF
#include "data_loader.hh"
#include <iosfwd>
#include <limits>
#include <optional>

enum class Method { natural, clamped, lagrange, barycentric };

enum class OutputFormat { csv, svg };

struct PipelineOptions {
    OutputFormat outputFormat = OutputFormat::csv;
    Method method = Method::natural;
    PointFormat format = PointFormat::automatic;
    std::size_t capacity = 65536;
    std::size_t chunkIntervals = 4096;
    Interval range{{-std::numeric_limits<double>::infinity(), 0},
                   { std::numeric_limits<double>::infinity(), 0}};
    std::optional<double> query;
    double step = 1.0;
};

class Pipeline {
public:
    explicit Pipeline(std::filesystem::path input, PipelineOptions options = {});
    void execute(std::ostream& output) const;
    void execute() const;
private:
    std::filesystem::path input;
    PipelineOptions options;
};

#endif // PIPELINEHEADERDEF
