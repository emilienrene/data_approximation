/// @file include/data_set/r_a_m_data_set.hh
#ifndef RAMDATASETHEADERDEF
#define RAMDATASETHEADERDEF
/* -------------------------------------------------------------------------- */
#include "data_set/data_set.hh"
#include <vector>

/**
 * Store the selected range of sorted samples in memory.
 */
class RAMDataSet : public DataSet
{

    /* ------------------------------------------------------------------------ */
    /* Methods                                                                  */
    /* ------------------------------------------------------------------------ */

public:
    //! Take ownership of the supplied, strictly ordered samples.
    /// @param points Finite samples in strictly increasing x order.
    explicit RAMDataSet(std::vector<DataPoint> points);
    /// @copydoc DataSet::size
    std::size_t size() const override;
    /// @copydoc DataSet::get_point
    DataPoint get_point(std::size_t index) const override;

    /// @copydoc DataSet::get_sample_interval
    Interval get_sample_interval(double x) const override;
    /// @copydoc DataSet::interval_index
    std::size_t interval_index(double x) const override;
    /// @copydoc DataSet::sample_indices
    std::pair<std::size_t, std::size_t> sample_indices(Interval range) const override;
    /// @copydoc DataSet::get_bounds
    Interval get_bounds() const override;

    /* ------------------------------------------------------------------------ */
    /* Members                                                                  */
    /* ------------------------------------------------------------------------ */

private:
    //! Selected samples in increasing x order.
    std::vector<DataPoint> data;
};

/* -------------------------------------------------------------------------- */
#endif // RAMDATASETHEADERDEF
