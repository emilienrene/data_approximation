#ifndef TEXTPOINTPARSERIMPLEMENTATIONDEF
#define TEXTPOINTPARSERIMPLEMENTATIONDEF

#include "text_point_parser.hh"
#include <cctype>
#include <sstream>
#include <stdexcept>
#include <string>

template <class Record>
std::optional<Record> TextPointParser<Record>::readNext() {
    std::string row;
    while (std::getline(*source, row)) {
        ++line;
        std::istringstream fields(row);
        fields >> std::ws;
        if (fields.eof()) continue;

        typename Record::Fields values;
        const auto invalid = [this] {
            return std::runtime_error("Invalid record on line " + std::to_string(line));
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
            throw std::runtime_error("Invalid record on line " + std::to_string(line) + ": " + error.what());
        }
    }
    if (source->bad() || !source->eof()) throw std::runtime_error("Error reading input stream");
    return std::nullopt;
}

template <class Record>
TextPointParser<Record>::TextPointParser(std::istream& input, Separator separator)
    : source(&input), separator(separator) {}

template <class Record>
void TextPointParser<Record>::begin(std::istream& input) {
    source = &input;
    line = 0;
}

#endif // TEXTPOINTPARSERIMPLEMENTATIONDEF
