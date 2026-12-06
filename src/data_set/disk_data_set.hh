#ifndef DISKDATASETHEADERDEF
#define DISKDATASETHEADERDEF
#include "data_set.hh"
#include "../point_parser/binary_parser.hh"
#include <string>
#include "../streamable/streamable.hh"

/**
 * Read selected knots from a sorted file of native double pairs in x, y order.
 */
class DiskDataSet : public DataSet, public Streamable<DataPoint> {
public:

    /* ------------------------------------------------------------------------ */
    /* Constructors/Destructors                                                 */
    /* ------------------------------------------------------------------------ */

    //! Open the selected range in the sorted file.
    //! Each cached block covers up to chunkIntervals intervals and both end knots.
    DiskDataSet(const std::string& filePath, Interval range, std::size_t chunkIntervals = 4096);

    /* ------------------------------------------------------------------------ */
    /* Methods                                                                  */
    /* ------------------------------------------------------------------------ */

    //! Return the number of records in this view.
    std::size_t size() const override;
    //! Return the sample at the zero-based index in this view.
    DataPoint get_point(std::size_t index) const override;
    //! Search the resident block first when consecutive queries lie nearby.
    std::size_t interval_index(double x) const override;
    //! Read knots for consecutive intervals without changing the stream cursor.
    std::vector<DataPoint> read_intervals(std::size_t first, std::size_t count) const override;
    std::size_t interval_count() const override;

    Interval get_sample_interval(double x) const override;
    std::pair<std::size_t, std::size_t> sample_indices(Interval range) const override;
    Interval get_bounds() const override;
    std::vector<DataPoint> chunk_streamer(std::size_t count = 4096) override;
    void rewind() override;

private:
    std::size_t nextInterval{};

    /* ------------------------------------------------------------------------ */
    /* Members                                                                  */
    /* ------------------------------------------------------------------------ */

    //! File reader for sorted sample records.
    BinaryParser reader;
    //! First file record, and selected record count.
    std::size_t offset{}, length;
    std::size_t chunkIntervals;
    //! Cache coordinates are relative to the selected range; streaming has its own cursor.
    mutable std::size_t cachedFirst{};
    mutable std::vector<DataPoint> cachedKnots;
};

#endif // DISKDATASETHEADERDEF
