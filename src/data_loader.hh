#pragma once

#include "data_set/data_set.hh"
#include "data_set/r_a_m_data_set.hh"
#include <filesystem>
#include <memory>

enum class PointFormat { automatic, csv, whitespace, binary };

class DataLoader {
public:
    // capacity is the maximum number of points held in a sorting run or RAM dataset.
    explicit DataLoader(const std::filesystem::path& input, std::size_t capacity = 65536,
                        PointFormat format = PointFormat::automatic);

    std::unique_ptr<RAMDataSet> get_data(Interval range) const;
    std::unique_ptr<DataSet> get_spline_data(Interval range) const;
    const std::filesystem::path& binary_path() const { return sortedPath; }

private:
    std::size_t capacity;
    std::filesystem::path sortedPath;
};
