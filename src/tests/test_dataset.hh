#ifndef TESTDATASETHEADERDEF
#define TESTDATASETHEADERDEF

/* -------------------------------------------------------------------------- */
#include "../data_set/data_set.hh"

#include <cassert>
#include <initializer_list>
#include <stdexcept>
#include <vector>

/**
 * A test double supplying already parsed, finite, strictly increasing samples.
 */

class TestDataSet : public DataSet
{

  /* ------------------------------------------------------------------------ */
  /* Methods                                                                  */
  /* ------------------------------------------------------------------------ */

public:
  //! Store known valid samples without invoking a parser or storage backend.
  TestDataSet(std::initializer_list<DataPoint> points);

  //! At an interior node choose its right interval; at the final node choose the last interval.
  Interval get_sample_interval(double x) const override;

  //! Expose the valid fixture through the production DataSet interface.
  std::size_t size() const override;
  DataPoint get_point(std::size_t index) const override;
  Interval get_bounds() const override;

    std::size_t interval_index(double x) const override;
    std::pair<std::size_t, std::size_t> sample_indices(Interval range) const override;

  /* ------------------------------------------------------------------------ */
  /* Members                                                                  */
  /* ------------------------------------------------------------------------ */

private:
  //! Samples owned by this fixture; test objects must not outlive it.
  std::vector<DataPoint> samples;
};

/* -------------------------------------------------------------------------- */
#endif //TESTDATASETHEADERDEF
