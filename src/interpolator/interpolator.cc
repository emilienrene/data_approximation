#include "interpolator.hh"
#include "../data_set/data_set.hh"

/* -------------------------------------------------------------------------- */

Interpolator::Interpolator(DataSet& data)
    : dataSet(data)
{

}

/* -------------------------------------------------------------------------- */

const DataSet& Interpolator::get_data_set()
{
    return dataSet;
}

/* -------------------------------------------------------------------------- */
