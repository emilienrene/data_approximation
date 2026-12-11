#ifndef BINARYPARSERIMPLEMENTATIONDEF
#define BINARYPARSERIMPLEMENTATIONDEF

#include "record_parser/binary_parser.hh"
#include <algorithm>
#include <array>
#include <limits>
#include <stdexcept>

template <class Record>
BinaryParser<Record>::BinaryParser(const std::filesystem::path &path, std::size_t recordBytes)
    : input(path, std::ios::binary | std::ios::ate), recordBytes(recordBytes)
{
    if (!input)
        throw std::runtime_error("Cannot open binary record file: " + path.string());
    if (!recordBytes)
        throw std::invalid_argument("Record size must be positive");
    const auto bytes = input.tellg();
    if (bytes < 0 || bytes % recordBytes != 0)
        throw std::runtime_error("Invalid binary record file: " + path.string());
    records = static_cast<std::size_t>(bytes / recordBytes);
}

template <class Record>
void BinaryParser<Record>::begin(std::istream &stream)
{
    if (input.is_open())
        input.close();
    source = &stream;
}

template <class Record>
std::size_t BinaryParser<Record>::record_count() const
{
    if (!input.is_open())
        throw std::logic_error("Indexed reads require a file-backed binary parser");
    return records;
}

template <class Record>
std::optional<Record> BinaryParser<Record>::readNext()
{
    const bool indexed = input.is_open();
    constexpr auto width = Record::num_elements * sizeof(double);
    if (indexed) {
        if (recordBytes != width) throw std::logic_error("Unexpected binary record width");
        if (nextSample == records) return std::nullopt;
        seek_records(nextSample, 1, width);
    }
    std::istream& stream = indexed ? input : *source;
    typename Record::Fields values;
    if (stream.read(reinterpret_cast<char*>(values.data()), width)) {
        Record result{values};
        if (indexed) ++nextSample;
        return result;
    }
    if (!indexed && !stream.bad() && stream.eof() && stream.gcount() == 0) return std::nullopt;
    throw std::runtime_error("Incomplete or unreadable binary record");
}

template <class Record>
void BinaryParser<Record>::seek_records(std::size_t index) {
    if (index > record_count()) throw std::out_of_range("Record position");
    nextSample = index;
}

template <class Record>
void BinaryParser<Record>::seek_records(std::size_t first, std::size_t count, std::size_t elementBytes) const
{
    const auto length = record_count();
    if (elementBytes != recordBytes)
        throw std::invalid_argument("Binary record size mismatch");
    if (first > length || count > length - first)
        throw std::out_of_range("Record range");
    if (!count)
        return;
    constexpr auto maximum = static_cast<std::size_t>(std::numeric_limits<std::streamsize>::max());
    if (count > maximum / elementBytes ||
        first > static_cast<std::size_t>(std::numeric_limits<std::streamoff>::max()) / elementBytes)
        throw std::length_error("Binary record read exceeds stream limits");
    input.seekg(static_cast<std::streamoff>(first * elementBytes));
    if (!input)
        throw std::runtime_error("Error seeking to binary record");
}

template <class Record>
void BinaryParser<Record>::read_records(std::size_t first, std::size_t count, Record *dest) const
{
    constexpr auto width = Record::num_elements * sizeof(double);
    static_assert(sizeof(typename Record::Fields) == width, "Block reads require densely packed fields");
    seek_records(first, count, width);

    // Read contiguous batches and construct each record before assigning it.
    constexpr auto capacity = std::max<std::size_t>(1, 4096 / width);
    std::array<typename Record::Fields, capacity> buffer;
    while (count) {
        const auto batch = std::min(count, capacity);
        if (!input.read(reinterpret_cast<char*>(buffer.data()), batch * width))
            throw std::runtime_error("Error reading binary records");
        for (std::size_t i = 0; i < batch; ++i) {
            *dest++ = Record{buffer[i]};
        }
        count -= batch;
    }
}

template <class Record>
void BinaryParser<Record>::write_records(std::ostream& output, const Record* records, std::size_t count)
{
    constexpr auto fields = Record::num_elements;
    constexpr auto capacity = std::max<std::size_t>(1, 4096 / (fields * sizeof(double)));
    std::array<double, capacity * fields> buffer;
    while (count) {
        const auto batch = std::min(count, capacity);
        for (std::size_t i = 0; i < batch; ++i)
            std::copy_n(records[i].data(), fields, buffer.data() + i * fields);
        if (!output.write(reinterpret_cast<const char*>(buffer.data()), batch * fields * sizeof(double)))
            throw std::runtime_error("Error writing binary records");
        records += batch;
        count -= batch;
    }
}

template <class Record>
BinaryParser<Record>::BinaryParser(std::istream &input)
    : source(&input) {}

template <class Record>
void BinaryParser<Record>::encode(std::ostream& output, const Record* records, std::size_t count) const {
    write_records(output, records, count);
}

#endif // BINARYPARSERIMPLEMENTATIONDEF
