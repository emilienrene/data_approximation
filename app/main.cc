/// @file app/main.cc
/* -------------------------------------------------------------------------- */
#include "../src/pipeline.hh"
#include <charconv>
#include <cmath>
#include <csignal>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string_view>

namespace {
constexpr auto usage =
    "Usage: main [--interactive [INPUT]]\n"
    "       main INPUT [--method natural|clamped|not-a-knot|lagrange|barycentric]\n"
    "            [--range LEFT RIGHT] [--at X | --step DX] [--capacity POINTS]\n"
    "            [--storage auto|ram|disk] [--chunk INTERVALS] [--format auto|csv|whitespace|binary]\n"
    "            [--output values|coefficients|svg | --dump | --plot] [--output-file PATH]\n"
    "Interactive exports and explicit --output choices save a file beside INPUT by default.\n"
    "Defaults: natural, all knots, step 1, capacity 65536, chunk 4096, storage auto, CSV output.\n"
    "Clamped uses zero slope at both endpoints. SVG requires gnuplot.\n";

/* -------------------------------------------------------------------------- */

Method method(std::string_view s) {
    if (s == "natural") return Method::natural;
    if (s == "clamped") return Method::clamped;
    if (s == "not-a-knot") return Method::not_a_knot;
    if (s == "lagrange") return Method::lagrange;
    if (s == "barycentric") return Method::barycentric;
    throw std::invalid_argument("Choose natural, clamped, not-a-knot, lagrange or barycentric.");
}

/* -------------------------------------------------------------------------- */

StorageMode storage_mode(std::string_view value) {
    if (value == "auto") return StorageMode::automatic;
    if (value == "ram") return StorageMode::ram;
    if (value == "disk") return StorageMode::disk;
    throw std::invalid_argument("Choose auto, ram or disk.");
}

/* -------------------------------------------------------------------------- */

PointFormat format(std::string_view s) {
    if (s == "auto") return PointFormat::automatic;
    if (s == "csv") return PointFormat::csv;
    if (s == "whitespace") return PointFormat::whitespace;
    if (s == "binary") return PointFormat::binary;
    throw std::invalid_argument("Choose auto, csv, whitespace or binary.");
}

/* -------------------------------------------------------------------------- */

OutputFormat output_format(std::string_view s) {
    if (s == "csv" || s == "values") return OutputFormat::csv;
    if (s == "dump" || s == "coefficients") return OutputFormat::coefficients;
    if (s == "svg") return OutputFormat::svg;
    throw std::invalid_argument("Choose values, coefficients or svg.");
}

/* -------------------------------------------------------------------------- */

double number(const std::string& token) {
    std::istringstream input(token);
    double value;
    if (!(input >> value) || !(input >> std::ws).eof() || !std::isfinite(value))
        throw std::invalid_argument("Expected a finite number: " + token);
    return value;
}

/* -------------------------------------------------------------------------- */

double step_size(const std::string& token) {
    double value = number(token);
    if (value <= 0) throw std::invalid_argument("Step must be positive.");
    return value;
}

/* -------------------------------------------------------------------------- */

std::size_t count(std::string_view token) {
    std::size_t value = 0;
    const char* end = token.data() + token.size();
    auto result = std::from_chars(token.data(), end, value);
    if (result.ec != std::errc{} || result.ptr != end || value == 0)
        throw std::invalid_argument("Expected a positive integer: " + std::string(token));
    return value;
}

/* -------------------------------------------------------------------------- */

Interval range(const std::string& left, const std::string& right) {
    return {{number(left), 0}, {number(right), 0}};
}

/* -------------------------------------------------------------------------- */

PipelineOptions parse(int argc, char** argv) {
    PipelineOptions options;
    bool exportRequested = false;
    bool stepGiven = false;
    for (int i = 2; i < argc; ++i) {
        std::string flag = argv[i];
        auto next = [&]() -> std::string {
            if (++i == argc) throw std::invalid_argument("Missing value for " + flag);
            return argv[i];
        };
        if (flag == "--plot") options.outputFormat = OutputFormat::svg;
        else if (flag == "--output") {
            options.outputFormat = output_format(next());
            exportRequested = true;
        } else if (flag == "--output-file") options.outputFile = next();
        else if (flag == "--dump") options.outputFormat = OutputFormat::coefficients;
        else if (flag == "--capacity") options.capacity = count(next());
        else if (flag == "--storage") options.storage = storage_mode(next());
        else if (flag == "--chunk") options.chunkIntervals = count(next());
        else if (flag == "--at") options.query = number(next());
        else if (flag == "--step") {
            stepGiven = true;
            options.step = step_size(next());
        } else if (flag == "--range") {
            auto left = next();
            options.range = range(left, next());
        } else if (flag == "--method") options.method = method(next());
        else if (flag == "--format") options.format = format(next());
        else throw std::invalid_argument("Unknown option: " + flag);
    }
    if (stepGiven && options.query)
        throw std::invalid_argument("Choose one of --step and --at.");
    if (options.outputFormat == OutputFormat::coefficients && (stepGiven || options.query))
        throw std::invalid_argument("Sampling options apply only to values or SVG output.");
    if (exportRequested && options.outputFile.empty())
        options.outputFile = default_output_file(argv[1], options.outputFormat);
    return options;
}

template<class Parse>

/* -------------------------------------------------------------------------- */

auto ask(std::string_view label, Parse parse_answer) {
    for (;;) {
        std::cerr << label << ": " << std::flush;
        std::string reply;
        if (!std::getline(std::cin, reply))
            throw std::runtime_error("Input ended before the configuration was complete.");
        try {
            return parse_answer(reply);
        } catch (const std::invalid_argument& error) {
            std::cerr << error.what() << '\n';
        }
    }
}

/* -------------------------------------------------------------------------- */

Pipeline interactive(std::filesystem::path path) {
    if (path.empty()) {
        path = ask("Input file", [](const std::string& s) {
            if (s.empty()) throw std::invalid_argument("Enter a file path.");
            return s;
        });
    }
    PipelineOptions options;
    options.format = ask("File format (auto/csv/whitespace/binary) [auto]", [&](auto& s) {
        return s.empty() ? options.format : format(s);
    });
    options.method = ask("Method (natural/clamped/not-a-knot/lagrange/barycentric) [natural]", [&](auto& s) {
        return s.empty() ? options.method : method(s);
    });
    options.range = ask("Knot range as LEFT RIGHT [all]", [&](auto& s) {
        if (s.empty()) return options.range;
        std::istringstream values(s);
        std::string left, right, extra;
        if (!(values >> left >> right) || values >> extra)
            throw std::invalid_argument("Enter two endpoints or press Enter for all knots.");
        return range(left, right);
    });
    options.capacity = ask("RAM capacity in points [65536]", [&](auto& s) {
        return s.empty() ? options.capacity : count(s);
    });
    if (options.method == Method::natural || options.method == Method::clamped ||
        options.method == Method::not_a_knot)
        options.chunkIntervals = ask("Spline chunk size in intervals [4096]", [&](auto& s) {
            return s.empty() ? options.chunkIntervals : count(s);
        });
    options.storage = ask("Computing storage (auto/ram/disk) [auto]", [&](auto& s) {
        return s.empty() ? options.storage : storage_mode(s);
    });
    options.outputFormat = ask("Output (values/coefficients/svg) [values]", [&](auto& s) {
        return s.empty() ? options.outputFormat : output_format(s);
    });
    if (options.outputFormat != OutputFormat::coefficients) {
        options.query = ask("Single query x [Enter to sample the range]", [](auto& s) -> std::optional<double> {
            if (s.empty()) return std::nullopt;
            return number(s);
        });
        if (!options.query)
            options.step = ask("Sampling step [1]", [&](auto& s) { return s.empty() ? options.step : step_size(s); });
    }
    const auto suggested = default_output_file(path, options.outputFormat);
    options.outputFile = ask("Output file [" + suggested.string() + "]", [&](auto& s) {
        return s.empty() ? suggested : std::filesystem::path(s);
    });
    return Pipeline(path, options);
}
}

/* -------------------------------------------------------------------------- */

int main(int argc, char** argv) {
#ifdef SIGPIPE
    // Let stream writes report a closed pipe so scoped resources can be released.
    std::signal(SIGPIPE, SIG_IGN);
#endif
    if (argc == 2 && std::string_view(argv[1]) == "--help") {
        std::cout << usage;
        return 0;
    }
    try {
        if (argc == 1 || std::string_view(argv[1]) == "--interactive") {
            if (argc > 3) throw std::invalid_argument("Usage: main --interactive [INPUT]");
            interactive(argc == 3 ? argv[2] : "").execute();
        } else {
            Pipeline(argv[1], parse(argc, argv)).execute();
        }
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}

/* -------------------------------------------------------------------------- */
