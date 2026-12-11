#ifndef TEXTPOINTPARSERIMPLEMENTATIONDEF
#define TEXTPOINTPARSERIMPLEMENTATIONDEF

#include "record_parser/text_point_parser.hh"
#include <cctype>
#include <iomanip>
#include <limits>
#include <locale>
#include <sstream>
#include <stdexcept>
#include <string>

template <class Record>
std::optional<Record> TextPointParser<Record>::readNext() {
    return decode(source ? *source : owned, line);
}

template <class Record>
std::optional<Record> TextPointParser<Record>::decode(std::istream& input, std::size_t& lineNumber) const {
    std::string row;
    while (std::getline(input, row)) {
        ++lineNumber;
        std::istringstream fields(row);
        fields.imbue(std::locale::classic());
        fields >> std::ws;
        if (fields.eof()) continue;

        typename Record::Fields values;
        const auto invalid = [lineNumber] {
            return std::runtime_error("Invalid record on line " + std::to_string(lineNumber));
        };
        for (std::size_t i = 0; i < Record::num_elements; ++i) {
            if (i > 0) {
                if (separator == Separator::comma) {
                    fields >> std::ws;
                    if (fields.get() != ',') throw invalid();
                } else if (!std::isspace(fields.peek())) {
                    throw invalid();
                }
            }
            if (!(fields >> values[i])) throw invalid();
        }
        if (!(fields >> std::ws).eof()) throw invalid();
        try {
            return Record{values};
        } catch (const std::invalid_argument& error) {
            throw std::runtime_error("Invalid record on line " + std::to_string(lineNumber) + ": " + error.what());
        }
    }
    if (input.bad() || !input.eof()) throw std::runtime_error("Error reading input stream");
    return std::nullopt;
}

template <class Record>
TextPointParser<Record>::TextPointParser(std::istream& input, Separator separator)
    : source(&input), separator(separator) {}

template <class Record>
void TextPointParser<Record>::begin(std::istream& input) {
    if (owned.is_open()) owned.close();
    if (indexed.is_open()) indexed.close();
    checkpoints.clear();
    records = 0;
    source = &input;
    line = 0;
}

template <class Record>
TextPointParser<Record>::TextPointParser(const std::filesystem::path& path, Separator format)
    : owned(path), indexed(path), source(nullptr), separator(format) {
    if (!owned || !indexed) throw std::runtime_error("Cannot open text record file");
    std::string row;
    std::size_t physicalLine = 0;
    while (indexed) {
        const auto offset = indexed.tellg();
        if (!std::getline(indexed, row)) break;
        if (row.find_first_not_of(" \t\r\n\f\v") != std::string::npos) {
            if (records % stride == 0) checkpoints.emplace_back(offset, physicalLine);
            ++records;
        }
        ++physicalLine;
    }
    if (indexed.bad() || !indexed.eof()) throw std::runtime_error("Cannot index text record file");
}

template <class Record>
std::size_t TextPointParser<Record>::record_count() const {
    if (!indexed.is_open()) throw std::logic_error("Indexed reads require an owned text file");
    return records;
}

template <class Record>
void TextPointParser<Record>::seek_records(std::size_t index) {
    const auto size = record_count();
    if (index > size) throw std::out_of_range("Text record position");
    owned.clear();
    if (index == size) {
        owned.seekg(0, std::ios::end);
        return;
    }
    const auto [offset, precedingLines] = checkpoints.at(index / stride);
    owned.seekg(offset);
    line = precedingLines;
    for (std::size_t i = index - index % stride; i < index; ++i)
        if (!decode(owned, line)) throw std::runtime_error("Unexpected end of indexed text file");
}

template <class Record>
void TextPointParser<Record>::read_records(std::size_t first, std::size_t count, Record* dest) const {
    const auto size = record_count();
    if (first > size || count > size - first) throw std::out_of_range("Text record range");
    if (!count) return;
    const auto [offset, precedingLines] = checkpoints.at(first / stride);
    indexed.clear();
    indexed.seekg(offset);
    auto lineNumber = precedingLines;
    for (std::size_t i = first - first % stride; i < first + count; ++i) {
        auto record = decode(indexed, lineNumber);
        if (!record) throw std::runtime_error("Unexpected end of indexed text file");
        if (i >= first) dest[i - first] = *record;
    }
}

template <class Record>
void TextPointParser<Record>::write_block(std::ostream& output, const Record* records,
                                          std::size_t count, char delimiter) {
    std::ostringstream buffer;
    buffer.imbue(std::locale::classic());
    buffer << std::setprecision(std::numeric_limits<double>::max_digits10);
    for (std::size_t i = 0; i < count; ++i) {
        for (std::size_t j = 0; j < Record::num_elements; ++j) {
            if (j) buffer << delimiter;
            buffer << records[i].data()[j];
        }
        buffer << '\n';
        if ((i + 1) % 256 == 0 || i + 1 == count) {
            output << buffer.str();
            if (!output) throw std::runtime_error("Cannot write text records");
            buffer.str({});
        }
    }
}

template <class Record>
void TextPointParser<Record>::encode(std::ostream& output, const Record* records, std::size_t count) const {
    write_block(output, records, count, separator == Separator::comma ? ',' : ' ');
}

#endif // TEXTPOINTPARSERIMPLEMENTATIONDEF
