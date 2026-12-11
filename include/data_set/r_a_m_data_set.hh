/// @file data_set/r_a_m_data_set.hh
#ifndef RAMDATASETHEADERDEF
#define RAMDATASETHEADERDEF
#include "data_set/data_set.hh"
#include <vector>
#include "record_parser/record_parser.hh"

/**
 * Store the selected range of sorted samples in memory.
 */
class RAMDataSet : public DataSet {
public:

    /* ------------------------------------------------------------------------ */
    /* Constructors/Destructors                                                 */
    /* ------------------------------------------------------------------------ */

    /**
     * Take ownership of the supplied, strictly ordered samples.
     *
     * @param points Finite samples in strictly increasing x order.
     */
    explicit RAMDataSet(std::vector<ScalarDataPoint> points);
    /// Consume ordered points from the parser's current position into RAM.
    /// @param parser Borrowed decoder. Construction consumes it through EOF.
    explicit RAMDataSet(RecordParser<ScalarDataPoint>& parser);

    /* ------------------------------------------------------------------------ */
    /* Methods                                                                  */
    /* ------------------------------------------------------------------------ */

    /// @copydoc DataSet::size
    std::size_t size() const override;
    /// @copydoc DataSet::get_point
    ScalarDataPoint get_point(std::size_t index) const override;
    /// @copydoc DataSet::read_intervals
    std::vector<ScalarDataPoint> read_intervals(std::size_t first, std::size_t count) const override;

    /// @copydoc DataSet::get_sample_interval
    Interval get_sample_interval(double x) const override;
    /// @copydoc DataSet::interval_index
    std::size_t interval_index(double x) const override;
    /// @copydoc DataSet::sample_indices
    std::pair<std::size_t, std::size_t> sample_indices(Interval range) const override;
    /// @copydoc DataSet::get_bounds
    Interval get_bounds() const override;

private:

    /* ------------------------------------------------------------------------ */
    /* Members                                                                  */
    /* ------------------------------------------------------------------------ */

    //! Selected samples in increasing x order.
    std::vector<ScalarDataPoint> data;
};

#endif // RAMDATASETHEADERDEF
