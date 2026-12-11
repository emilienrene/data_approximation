/// @file include/data_set/disk_data_set.hh
#ifndef DISKDATASETHEADERDEF
#define DISKDATASETHEADERDEF
/* -------------------------------------------------------------------------- */
#include "data_set/data_set.hh"
#include "point_parser/binary_parser.hh"
#include <string>
#include "streamable/streamable.hh"

/**
 * Read selected knots from a sorted file of native double pairs in x, y order.
 */
class DiskDataSet : public DataSet, public Streamable<DataPoint>
{

    /* ------------------------------------------------------------------------ */
    /* Methods                                                                  */
    /* ------------------------------------------------------------------------ */

public:
    //! Open the selected range in the sorted file.
    //! Each cached block covers up to chunkIntervals intervals and both end knots.
    /// @param filePath Sorted file of native binary (x, y) double pairs.
    /// @param range Inclusive x bounds selecting the records in this view.
    /// @param chunkIntervals Positive maximum number of intervals per lookup block.
    DiskDataSet(const std::string& filePath, Interval range, std::size_t chunkIntervals = 4096);
    /// @copydoc DataSet::size
    std::size_t size() const override;
    /// @copydoc DataSet::get_point
    DataPoint get_point(std::size_t index) const override;
    /// @copydoc DataSet::interval_index
    /// Checks the cached knot block before searching the rest of the view.
    std::size_t interval_index(double x) const override;
    /// @copydoc Streamable::read_intervals
    std::vector<DataPoint> read_intervals(std::size_t first, std::size_t count) const override;
    /// @copydoc Streamable::interval_count
    std::size_t interval_count() const override;

    /// @copydoc DataSet::get_sample_interval
    Interval get_sample_interval(double x) const override;
    /// @copydoc DataSet::sample_indices
    std::pair<std::size_t, std::size_t> sample_indices(Interval range) const override;
    /// @copydoc DataSet::get_bounds
    Interval get_bounds() const override;
    /// @copydoc Streamable::chunk_streamer
    std::vector<DataPoint> chunk_streamer(std::size_t count = 4096) override;
    /// @copydoc Streamable::rewind
    void rewind() override;

    /* ------------------------------------------------------------------------ */
    /* Members                                                                  */
    /* ------------------------------------------------------------------------ */

private:
    /// Next interval returned by sequential streaming.
    std::size_t nextInterval{};
    //! File reader for sorted sample records.
    BinaryParser reader;
    //! First file record, and selected record count.
    std::size_t offset{}, length;
    /// Maximum number of intervals held in each disk block.
    std::size_t chunkIntervals;
    //! Cache coordinates are relative to the selected range; streaming has its own cursor.
    mutable std::size_t cachedFirst{};
    mutable std::vector<DataPoint> cachedKnots;
};

/* -------------------------------------------------------------------------- */
#endif // DISKDATASETHEADERDEF
