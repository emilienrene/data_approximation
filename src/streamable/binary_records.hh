#pragma once

#include <cstddef>
#include <filesystem>
#include <fstream>
#include <limits>
#include <stdexcept>
#include <type_traits>

// Headerless native records. Each reader owns its file stream.
template<class Record>
class BinaryRecords {
    static_assert(std::is_trivially_copyable_v<Record>);
public:
    explicit BinaryRecords(const std::filesystem::path& path)
        : input(path, std::ios::binary | std::ios::ate) {
        if (!input)
            throw std::runtime_error("Cannot open binary record file: " + path.string());
        const auto bytes = input.tellg();
        if (bytes < 0 || bytes % sizeof(Record) != 0)
            throw std::runtime_error("Invalid binary record file: " + path.string());
        length = static_cast<std::size_t>(bytes / sizeof(Record));
    }
    std::size_t size() const { return length; }
    void read(std::size_t first, std::size_t count, Record* dest) const {
        if (first > length || count > length - first) throw std::out_of_range("Record range");
        if (!count) return;
        constexpr auto maximum = static_cast<std::size_t>(std::numeric_limits<std::streamsize>::max());
        if (count > maximum / sizeof(Record) ||
            first > static_cast<std::size_t>(std::numeric_limits<std::streamoff>::max()) / sizeof(Record))
            throw std::length_error("Binary record read exceeds stream limits");
        input.seekg(static_cast<std::streamoff>(first * sizeof(Record)));
        if (!input || !input.read(reinterpret_cast<char*>(dest),
                                  static_cast<std::streamsize>(count * sizeof(Record))))
            throw std::runtime_error("Error reading binary records");
    }
private:
    mutable std::ifstream input;
    std::size_t length;
};
