#ifndef DATASETHEADERDEF
#define DATASETHEADERDEF

#include "../types/interval.hh"
#include <utility>
#include <cstddef>

/**
 * Read-only view of samples with strictly increasing x coordinates.
 */
class DataSet
{
public:
    /* ------------------------------------------------------------------------ */
    /* Constructors/Destructors                                                 */
    /* ------------------------------------------------------------------------ */

    //! Destroy the DataSet object.
    virtual ~DataSet() = 0;

    /* ------------------------------------------------------------------------ */
    /* Methods                                                                  */
    /* ------------------------------------------------------------------------ */

    //! Return the number of records in this view.
    virtual std::size_t size() const = 0;
    //! Return the sample at the zero-based index in this view.
    virtual DataPoint get_point(std::size_t index) const = 0;
    //! Find the neighboring samples that bracket x.
    virtual Interval get_sample_interval(double x) const = 0;
    //! Left index of the enclosing interval. At an interior knot use its right interval.
    //! A singleton has index zero. Empty or out-of-domain queries throw.
    virtual std::size_t interval_index(double x) const = 0;
    //! Half-open record indices for the closed coordinate range.
    virtual std::pair<std::size_t, std::size_t> sample_indices(Interval range) const = 0;
    //! Return the first and last samples in the selected range.
    virtual Interval get_bounds() const = 0;
};

#endif // DATASETHEADERDEF
