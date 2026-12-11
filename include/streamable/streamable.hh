/// @file include/streamable/streamable.hh
#ifndef STREAMABLEHEADERDEF
#define STREAMABLEHEADERDEF
/* -------------------------------------------------------------------------- */
#include <cstddef>
#include <vector>

/// Positions and counts are in intervals. A knot block includes both endpoints,
/// whereas a polynomial block contains one record per interval.
/// @tparam Record Element returned in each interval block.
template <class Record>
class Streamable
{

    /* ------------------------------------------------------------------------ */
    /* Methods                                                                  */
    /* ------------------------------------------------------------------------ */

public:
    /// Destroy the stream through the interval-read interface.
    virtual ~Streamable() = 0;
    /// Return the number of intervals available to read.
    /// @return Total number of readable intervals.
    virtual std::size_t interval_count() const = 0;
    /// Read an indexed block without moving the sequential cursor.
    /// @param first Zero-based first interval. The interval count denotes end of stream.
    /// @param count Maximum number of intervals requested.
    /// @return Records covering the available intervals, or an empty vector for an empty block.
    virtual std::vector<Record> read_intervals(std::size_t first, std::size_t count) const = 0;

    /// Return the next block and advance by the intervals read. A zero request is invalid.
    /// @param count Positive maximum number of intervals to consume.
    /// @return The next block of records, or an empty vector at end of stream.
    virtual std::vector<Record> chunk_streamer(std::size_t count = 4096) = 0;
    /// Reset the next sequential read to interval zero.
    virtual void rewind() = 0;
};

/* -------------------------------------------------------------------------- */
#endif // STREAMABLEHEADERDEF
