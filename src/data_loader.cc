/// @file src/data_loader.cc
/* -------------------------------------------------------------------------- */
#include "data_loader.hh"
#include "data_set/disk_data_set.hh"
#include "point_parser/binary_parser.hh"
#include "point_parser/c_s_v_parser.hh"
#include "point_parser/white_space_parser.hh"
#include "streamable/temporary_directory.hh"
#include <algorithm>
#include <fstream>
#include <stdexcept>
#include <vector>

namespace fs = std::filesystem;

/* -------------------------------------------------------------------------- */

static std::ofstream output_file(const fs::path& path) {
    std::ofstream output;
    output.exceptions(std::ios::badbit | std::ios::failbit);
    output.open(path, std::ios::binary);
    return output;
}

/* -------------------------------------------------------------------------- */

static void save_run(std::vector<DataPoint>& points, const fs::path& path) {
    std::sort(points.begin(), points.end(), [](const DataPoint& a, const DataPoint& b) {
        return a.x() < b.x();
    });
    for (std::size_t i = 1; i < points.size(); ++i)
        if (points[i - 1].x() == points[i].x())
            throw std::invalid_argument("Duplicate sample x");
    auto output = output_file(path);
    if (!points.empty())
        output.write(reinterpret_cast<const char*>(points.data()), points.size() * sizeof(DataPoint));
    output.close();
    points.clear();
}

/* -------------------------------------------------------------------------- */

static void merge_runs(const fs::path& left, const fs::path& right, const fs::path& destination) {
    std::ifstream a(left, std::ios::binary), b(right, std::ios::binary);
    if (!a || !b) throw std::runtime_error("Cannot open sorting run");
    auto output = output_file(destination);
    BinaryParser leftParser(a), rightParser(b);
    auto p = leftParser.readNext(), q = rightParser.readNext();
    while (p || q) {
        if (p && q && p->x() == q->x()) throw std::invalid_argument("Duplicate sample x");
        if (!q || (p && p->x() < q->x())) {
            output.write(reinterpret_cast<const char*>(&*p), sizeof(DataPoint));
            p = leftParser.readNext();
        } else {
            output.write(reinterpret_cast<const char*>(&*q), sizeof(DataPoint));
            q = rightParser.readNext();
        }
    }
    output.close();
    a.close();
    b.close();
    fs::remove(left);
    fs::remove(right);
}

/* -------------------------------------------------------------------------- */

DataLoader::DataLoader(const fs::path& inputPath, std::size_t capacity, PointFormat format)
    : capacity(capacity) {
    if (!capacity) throw std::invalid_argument("Capacity must be positive");
    std::ifstream input(inputPath, std::ios::binary);
    if (!input) throw std::runtime_error("Cannot open input file: " + inputPath.string());
    if (format == PointFormat::automatic) {
        if (inputPath.extension() == ".csv") format = PointFormat::csv;
        else if (inputPath.extension() == ".bin") format = PointFormat::binary;
        else format = PointFormat::whitespace;
    }
    const auto base = fs::absolute(inputPath);
    auto scratch = scratch_files::create_directory(base.parent_path());
    std::size_t sequence = 0;
    auto next_path = [&] { return *scratch / std::to_string(sequence++); };
    std::vector<fs::path> levels;
    std::vector<DataPoint> points;
    points.reserve(capacity);
    std::unique_ptr<PointParser> parser;
    if (format == PointFormat::csv) parser = std::make_unique<CSVParser>(input);
    else if (format == PointFormat::binary) parser = std::make_unique<BinaryParser>(input);
    else parser = std::make_unique<WhiteSpaceParser>(input);
    while (auto point = parser->readNext()) {
        points.push_back(*point);
        if (points.size() != capacity) continue;
        auto run = next_path();
        save_run(points, run);
        std::size_t level = 0;
        while (level < levels.size() && !levels[level].empty()) {
            auto merged = next_path();
            merge_runs(levels[level], run, merged);
            levels[level++].clear();
            run = merged;
        }
        if (level == levels.size()) levels.emplace_back();
        levels[level] = run;
    }
    auto result = next_path();
    save_run(points, result);
    for (auto& run : levels) {
        if (run.empty()) continue;
        auto merged = next_path();
        merge_runs(run, result, merged);
        result = merged;
    }
    // A hard link publishes the complete file without overwriting the user's source.
    for (std::size_t suffix = 0;; ++suffix) {
        auto path = fs::path(base.string() + ".sorted" +
                             (suffix ? "." + std::to_string(suffix) : "") + ".bin");
        std::error_code error;
        fs::create_hard_link(result, path, error);
        if (!error) { sortedPath = std::move(path); break; }
        if (error != std::errc::file_exists)
            throw fs::filesystem_error("Publish sorted data", path, error);
    }
}

/* -------------------------------------------------------------------------- */

static std::unique_ptr<RAMDataSet> load_ram(const DiskDataSet& selection) {
    auto points = selection.read_intervals(0, selection.interval_count());
    if (selection.size() == 1) points.push_back(selection.get_point(0));
    return std::make_unique<RAMDataSet>(std::move(points));
}

/* -------------------------------------------------------------------------- */

std::unique_ptr<RAMDataSet> DataLoader::get_data(Interval range) const {
    DiskDataSet selection(sortedPath.string(), range);
    if (selection.size() > capacity)
        throw std::length_error("Selected samples exceed RAM capacity");
    return load_ram(selection);
}

/* -------------------------------------------------------------------------- */

std::unique_ptr<DataSet> DataLoader::get_spline_data(Interval range, std::size_t chunkIntervals) const {
    auto selection = std::make_unique<DiskDataSet>(sortedPath.string(), range, chunkIntervals);
    if (selection->size() > capacity) return selection;
    return load_ram(*selection);
}

/* -------------------------------------------------------------------------- */

const std::filesystem::path& DataLoader::binary_path() const { return sortedPath; }

/* -------------------------------------------------------------------------- */
