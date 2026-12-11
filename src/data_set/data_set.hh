#ifndef DATASETHEADERDEF
#define DATASETHEADERDEF

#include "../types/interval.hh"
#include <utility>
#include <vector>
#include <cstddef>

/**
 * Read-only view of samples with strictly increasing input keys (lexicographic for multiple inputs).
 */
template<std::size_t Inputs = 1, std::size_t Outputs = 1>
class DataSet
{
public:
    /* ------------------------------------------------------------------------ */
    /* Constructors/Destructors                                                 */
    /* ------------------------------------------------------------------------ */

    /// Destroy a dataset through its read-only interface.
    virtual ~DataSet() = 0;

    /* ------------------------------------------------------------------------ */
    /* Methods                                                                  */
    /* ------------------------------------------------------------------------ */

    /**
     * Return the number of records in this view.
     *
     * @return Number of knots in this view.
     */
    virtual std::size_t size() const = 0;
    /**
     * Return the sample at the zero-based index in this view.
     *
     * @param index Zero-based knot index within this view.
     * @return A copy of the indexed sample.
     * @throws std::out_of_range If index is outside the view.
     */
    virtual DataPoint<Inputs, Outputs> get_point(std::size_t index) const = 0;
    /**
     * Read indexed intervals without changing the sequential position of a streamable dataset.
     *
     * @param first Zero-based interval index, or the interval count for an empty block.
     * @param count Maximum number of intervals to read.
     * @return Both endpoints and all intervening knots for the available
     *     intervals, or an empty vector when no intervals are read.
     * @throws std::out_of_range If first exceeds the number of intervals.
     */
    virtual std::vector<DataPoint<Inputs, Outputs>> read_intervals(std::size_t first, std::size_t count) const = 0;
    /**
     * Find the neighboring samples that bracket x.
     *
     * @param x Coordinate within the sample bounds.
     * @return Endpoints of the interval containing x. A singleton supplies both endpoints.
     */
    virtual Interval<Inputs, Outputs> get_sample_interval(typename DataPoint<Inputs, Outputs>::Input x) const = 0;
    /**
     * Left index of the enclosing interval. At an interior knot use its right interval.
     * A singleton has index zero. Empty or out-of-domain queries throw.
     *
     * @param x Coordinate within the sample bounds.
     * @return Index of the left knot, choosing the interval to the right at an interior knot.
     * @throws std::out_of_range If the view is empty or x lies outside it.
     */
    virtual std::size_t interval_index(typename DataPoint<Inputs, Outputs>::Input x) const = 0;
    /**
     * Half-open record indices for the closed coordinate range.
     *
     * @param range Inclusive lower and upper x coordinates.
     * @return Half-open index range [first, end) of matching knots.
     */
    virtual std::pair<std::size_t, std::size_t> sample_indices(Interval<Inputs, Outputs> range) const = 0;
    /**
     * Return the first and last samples in the selected range.
     *
     * @return First and last sample in the view.
     * @throws std::out_of_range If the dataset is empty.
     */
    virtual Interval<Inputs, Outputs> get_bounds() const = 0;

private:
    /// Find the first key greater than x (upper), or greater than or equal to x.
    std::size_t sorted_sample_bound(typename DataPoint<Inputs, Outputs>::Input x, bool upper) const;
};

#include "data_set.cc"

#endif // DATASETHEADERDEF
