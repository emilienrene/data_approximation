/// @file data_set/disk_data_set.hh
#ifndef DISKDATASETHEADERDEF
#define DISKDATASETHEADERDEF
#include "data_set/data_set.hh"
#include "record_parser/record_parser.hh"
#include <memory>
#include <string>
#include "streamable/streamable.hh"

/**
 * Read selected knots from a sorted file of native double pairs in x, y order.
 */
class DiskDataSet : public DataSet, public Streamable<ScalarDataPoint> {
public:

    /* ------------------------------------------------------------------------ */
    /* Constructors/Destructors                                                 */
    /* ------------------------------------------------------------------------ */

    /**
     * Open the selected range in the sorted file.
     * Each cached block covers up to chunkIntervals intervals and both end knots.
     *
     * @param filePath Sorted file of native binary (x, y) double pairs.
     * @param range Inclusive x bounds selecting the records in this view.
     * @param chunkIntervals Positive maximum number of intervals per lookup block.
     */
    DiskDataSet(const std::string& filePath, Interval range, std::size_t chunkIntervals = 4096);

    /// Open a range of a stable file already sorted by strictly increasing x.
    /// @param parser Owned native-format parser with indexed access.
    /// @param range Inclusive x bounds.
    /// @param chunkIntervals Positive number of intervals per lookup block.
    DiskDataSet(std::unique_ptr<RecordParser<ScalarDataPoint>> parser, Interval range,
                std::size_t chunkIntervals = 4096);

    /* ------------------------------------------------------------------------ */
    /* Methods                                                                  */
    /* ------------------------------------------------------------------------ */

    /// @copydoc DataSet::size
    std::size_t size() const override;
    /// @copydoc DataSet::get_point
    ScalarDataPoint get_point(std::size_t index) const override;
    /**
     * @copydoc DataSet::interval_index
     * Checks the cached knot block before searching the rest of the view.
     */
    std::size_t interval_index(double x) const override;
    /// @copydoc DataSet::read_intervals
    std::vector<ScalarDataPoint> read_intervals(std::size_t first, std::size_t count) const override;
    /// @return Number of intervals in the selected knot range.
    std::size_t interval_count() const;

    /// @copydoc DataSet::get_sample_interval
    Interval get_sample_interval(double x) const override;
    /// @copydoc DataSet::sample_indices
    std::pair<std::size_t, std::size_t> sample_indices(Interval range) const override;
    /// @copydoc DataSet::get_bounds
    Interval get_bounds() const override;
    /// @copydoc Streamable::chunk_streamer
    std::vector<ScalarDataPoint> chunk_streamer(std::size_t count = 4096) override;
    /// Restart sequential reads at the first interval of the selected view.
    void rewind();

private:
    /// Index of the next interval consumed by sequential reads.
    std::size_t nextInterval{};

    /* ------------------------------------------------------------------------ */
    /* Members                                                                  */
    /* ------------------------------------------------------------------------ */

    //! File reader for sorted sample records.
    std::unique_ptr<RecordParser<ScalarDataPoint>> reader;
    //! First file record, and selected record count.
    std::size_t offset{};
    /// Number of records selected in this dataset view.
    std::size_t length;
    /// Maximum interval count per cached or streamed block.
    std::size_t chunkIntervals;
    //! Cache coordinates are relative to the selected range; streaming has its own cursor.
    mutable std::size_t cachedFirst{};
    /// Cached knot block for indexed lookups.
    mutable std::vector<ScalarDataPoint> cachedKnots;
};

#endif // DISKDATASETHEADERDEF
