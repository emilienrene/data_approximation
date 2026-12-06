#ifndef STREAMABLEHEADERDEF
#define STREAMABLEHEADERDEF
#include <algorithm>
#include <cstddef>
#include <stdexcept>
#include <vector>

/// Positions and counts are in intervals. A knot block includes both endpoints,
/// whereas a polynomial block contains one record per interval.
template<class Record>
class Streamable {
public:
    virtual ~Streamable() = 0;
    /// Return the number of intervals available to read.
    virtual std::size_t interval_count() const = 0;
    /// Read an indexed block without moving the sequential cursor.
    virtual std::vector<Record> read_intervals(std::size_t first, std::size_t count) const = 0;

    /// Return the next block and advance by the intervals read. A zero request is invalid.
    virtual std::vector<Record> chunk_streamer(std::size_t count = 4096) = 0;
    /// Reset the next sequential read to interval zero.
    virtual void rewind() = 0;

private:
    std::size_t position{};
};

template<class Record>
Streamable<Record>::~Streamable() = default;

template<class Record>
std::vector<Record> Streamable<Record>::chunk_streamer(std::size_t count) {
    if (!count) throw std::invalid_argument("Chunk size must be positive");
    count = std::min(count, interval_count() - position);
    auto block = read_intervals(position, count);
    position += count;
    return block;
}

template<class Record>
void Streamable<Record>::rewind() {
    position = 0;
}

#endif // STREAMABLEHEADERDEF
