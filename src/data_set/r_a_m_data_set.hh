#ifndef RAMDATASETHEADERDEF
#define RAMDATASETHEADERDEF
#include "data_set.hh"
#include <vector>
#include <stdexcept>

/**
 * Store the selected range of sorted samples in memory.
 */
template<std::size_t N = 1, std::size_t M = 1>
class RAMDataSet : public DataSet<N, M> {
public:

    /* ------------------------------------------------------------------------ */
    /* Constructors/Destructors                                                 */
    /* ------------------------------------------------------------------------ */

    /**
     * Take ownership of the supplied, strictly ordered samples.
     *
     * @param points Finite samples in strictly increasing input-key order.
     */
    explicit RAMDataSet(std::vector<DataPoint<N, M>> points);

    /* ------------------------------------------------------------------------ */
    /* Methods                                                                  */
    /* ------------------------------------------------------------------------ */

    /// @copydoc DataSet::size
    std::size_t size() const override;
    /// @copydoc DataSet::get_point
    DataPoint<N, M> get_point(std::size_t index) const override;
    /// @copydoc DataSet::read_intervals
    std::vector<DataPoint<N, M>> read_intervals(std::size_t first, std::size_t count) const override;

    /// @copydoc DataSet::get_sample_interval
    Interval<N, M> get_sample_interval(typename DataPoint<N, M>::Input x) const override;
    /// @copydoc DataSet::interval_index
    std::size_t interval_index(typename DataPoint<N, M>::Input x) const override;
    /// @copydoc DataSet::sample_indices
    std::pair<std::size_t, std::size_t> sample_indices(Interval<N, M> range) const override;
    /// @copydoc DataSet::get_bounds
    Interval<N, M> get_bounds() const override;

private:

    /* ------------------------------------------------------------------------ */
    /* Members                                                                  */
    /* ------------------------------------------------------------------------ */

    //! Selected samples in increasing x order.
    std::vector<DataPoint<N, M>> data;
};

#include "r_a_m_data_set.cc"

#endif // RAMDATASETHEADERDEF
