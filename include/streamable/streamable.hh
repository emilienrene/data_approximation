/// @file streamable/streamable.hh
#ifndef STREAMABLEHEADERDEF
#define STREAMABLEHEADERDEF
#include <cstddef>
#include <vector>

/**
 * Positions and counts are in intervals. A knot block includes both endpoints,
 * so consecutive knot blocks share one endpoint,
 * whereas a polynomial block contains one record per interval.
 *
 * @tparam Record Element returned in each interval block.
 */
template <class Record>
class Streamable
{
public:
    /// Destroy the stream through the sequential interface.
    virtual ~Streamable() = 0;
    /**
     * Read the next block and advance by the number of intervals it covers.
     * A live source waits for data or a definitive end. A short block may
     * still be followed by more data.
     *
     * @param count Positive maximum number of intervals to consume.
     * @return The next block of records, or an empty vector at end of stream.
     * @throws std::invalid_argument If count is zero.
     */
    virtual std::vector<Record> chunk_streamer(std::size_t count = 4096) = 0;
};

template<class Record>
Streamable<Record>::~Streamable() = default;

#endif // STREAMABLEHEADERDEF
