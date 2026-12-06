#include "binary_parser.hh"
#include <cmath>
#include <stdexcept>

BinaryParser::BinaryParser(const std::filesystem::path& path, std::size_t recordBytes)
    : input(path, std::ios::binary | std::ios::ate), recordBytes(recordBytes) {
    if (!input) throw std::runtime_error("Cannot open binary record file: " + path.string());
    if (!recordBytes) throw std::invalid_argument("Record size must be positive");
    const auto bytes = input.tellg();
    if (bytes < 0 || bytes % recordBytes != 0)
        throw std::runtime_error("Invalid binary record file: " + path.string());
    records = static_cast<std::size_t>(bytes / recordBytes);
}

void BinaryParser::begin(std::istream& stream) {
    if (input.is_open()) input.close();
    PointParser::begin(stream);
}

std::size_t BinaryParser::record_count() const {
    if (!input.is_open()) throw std::logic_error("Indexed reads require a file-backed binary parser");
    return records;
}

std::optional<DataPoint> BinaryParser::readNext() {
    if (input.is_open()) {
        if (recordBytes != sizeof(DataPoint)) throw std::logic_error("Expected binary sample records");
        if (nextSample == records) return std::nullopt;
        DataPoint point;
        read_records(nextSample, 1, &point);
        ++nextSample;
        if (!std::isfinite(point.x) || !std::isfinite(point.y))
            throw std::invalid_argument("Non-finite binary sample");
        return point;
    }
    if (!source) throw std::logic_error("No binary input stream");
    double values[2];
    if (source->read(reinterpret_cast<char*>(values), sizeof(values))) {
        if (!std::isfinite(values[0]) || !std::isfinite(values[1]))
            throw std::invalid_argument("Non-finite binary sample");
        return DataPoint{values[0], values[1]};
    }
    if (!source->bad() && source->eof() && source->gcount() == 0) return std::nullopt;
    throw std::runtime_error("Incomplete or unreadable binary point");
}
