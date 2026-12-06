#ifndef RAMDATASETHEADERDEF
#define RAMDATASETHEADERDEF
#include "data_set.hh"
#include <vector>

/**
 * Store the selected range of sorted samples in memory.
 */
class RAMDataSet : public DataSet {
public:

    /* ------------------------------------------------------------------------ */
    /* Constructors/Destructors                                                 */
    /* ------------------------------------------------------------------------ */

    //! Take ownership of the supplied, strictly ordered samples.
    explicit RAMDataSet(std::vector<DataPoint> points);

    /* ------------------------------------------------------------------------ */
    /* Methods                                                                  */
    /* ------------------------------------------------------------------------ */

    //! Return the number of records in this view.
    std::size_t size() const override;
    //! Return the sample at the zero-based index in this view.
    DataPoint get_point(std::size_t index) const override;

    Interval get_sample_interval(double x) const override;
    std::size_t interval_index(double x) const override;
    std::pair<std::size_t, std::size_t> sample_indices(Interval range) const override;
    Interval get_bounds() const override;

private:

    /* ------------------------------------------------------------------------ */
    /* Members                                                                  */
    /* ------------------------------------------------------------------------ */

    //! Selected samples in increasing x order.
    std::vector<DataPoint> data;
};

#endif // RAMDATASETHEADERDEF
