/// @file src/point_parser/binary_parser.cc
/* -------------------------------------------------------------------------- */
#include "point_parser/binary_parser.hh"
#include <algorithm>
#include <array>
#include <limits>
#include <stdexcept>

/* -------------------------------------------------------------------------- */

BinaryParser::BinaryParser(const std::filesystem::path& path, std::size_t recordBytes)
    : input(path, std::ios::binary | std::ios::ate), recordBytes(recordBytes) {
    if (!input) throw std::runtime_error("Cannot open binary record file: " + path.string());
    if (!recordBytes) throw std::invalid_argument("Record size must be positive");
    const auto bytes = input.tellg();
    if (bytes < 0 || bytes % recordBytes != 0)
        throw std::runtime_error("Invalid binary record file: " + path.string());
    records = static_cast<std::size_t>(bytes / recordBytes);
}

/* -------------------------------------------------------------------------- */

void BinaryParser::begin(std::istream& stream) {
    if (input.is_open()) input.close();
    PointParser::begin(stream);
}

/* -------------------------------------------------------------------------- */

std::size_t BinaryParser::record_count() const {
    if (!input.is_open()) throw std::logic_error("Indexed reads require a file-backed binary parser");
    return records;
}

/* -------------------------------------------------------------------------- */

std::optional<DataPoint> BinaryParser::readNext() {
    if (input.is_open()) {
        if (recordBytes != 2 * sizeof(double)) throw std::logic_error("Expected binary sample records");
        if (nextSample == records) return std::nullopt;
        double values[2];
        read_record_bytes(nextSample, 1, sizeof(values), reinterpret_cast<char*>(values));
        DataPoint point{values[0], values[1]};
        ++nextSample;
        return point;
    }
    if (!source) throw std::logic_error("No binary input stream");
    double values[2];
    if (source->read(reinterpret_cast<char*>(values), sizeof(values))) {
        return DataPoint{values[0], values[1]};
    }
    if (!source->bad() && source->eof() && source->gcount() == 0) return std::nullopt;
    throw std::runtime_error("Incomplete or unreadable binary point");
}

/* -------------------------------------------------------------------------- */

void BinaryParser::seek_records(std::size_t first, std::size_t count, std::size_t elementBytes) const {
    const auto length = record_count();
    if (elementBytes != recordBytes) throw std::invalid_argument("Binary record size mismatch");
    if (first > length || count > length - first) throw std::out_of_range("Record range");
    if (!count) return;
    constexpr auto maximum = static_cast<std::size_t>(std::numeric_limits<std::streamsize>::max());
    if (count > maximum / elementBytes ||
        first > static_cast<std::size_t>(std::numeric_limits<std::streamoff>::max()) / elementBytes)
        throw std::length_error("Binary record read exceeds stream limits");
    input.seekg(static_cast<std::streamoff>(first * elementBytes));
    if (!input) throw std::runtime_error("Error seeking to binary record");
}

/* -------------------------------------------------------------------------- */

void BinaryParser::read_record_bytes(std::size_t first, std::size_t count, std::size_t elementBytes, char* dest) const {
    seek_records(first, count, elementBytes);
    if (count && !input.read(dest, static_cast<std::streamsize>(count * elementBytes)))
        throw std::runtime_error("Error reading binary records");
}

/* -------------------------------------------------------------------------- */

void BinaryParser::read_points(std::size_t first, std::size_t count, DataPoint* dest) const {
    using Coordinates = double[2];
    seek_records(first, count, sizeof(Coordinates));
    // Decode consecutive records in bounded batches, validating each point before assignment.
    std::array<Coordinates, 256> buffer;
    while (count) {
        const auto batch = std::min(count, buffer.size());
        if (!input.read(reinterpret_cast<char*>(buffer.data()), batch * sizeof(Coordinates)))
            throw std::runtime_error("Error reading binary samples");
        for (std::size_t i = 0; i < batch; ++i)
            *dest++ = DataPoint{buffer[i][0], buffer[i][1]};
        count -= batch;
    }
}

/* -------------------------------------------------------------------------- */

BinaryParser::BinaryParser(std::istream& input)
    : PointParser(input) {}

/* -------------------------------------------------------------------------- */
