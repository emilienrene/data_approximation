#pragma once
#include "binary_records.hh"
#include "streamable.hh"
#include <array>
#include <filesystem>

// Coefficients of 1, (x - x_i), (x - x_i)^2, (x - x_i)^3.
using SplinePolynomial = std::array<double, 4>;

class SplineCoefficients : public Streamable<SplinePolynomial> {
public:
    explicit SplineCoefficients(const std::filesystem::path& filePath) : fileReader(filePath) {}
    std::size_t size() const { return fileReader.size(); }
    std::vector<SplinePolynomial> chunk_streamer(std::size_t count = 4096) override;
    void rewind() override { cursor = 0; }
    SplinePolynomial at(std::size_t index) const;
private:
    // Owns an input stream and a record count. Coefficients stay in the file.
    BinaryRecords<SplinePolynomial> fileReader;
    std::size_t cursor{};
};
