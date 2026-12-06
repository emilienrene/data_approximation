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
  TestDataSet(std::initializer_list<DataPoint> points) : samples(points) {}

  //! At an interior node choose its right interval; at the final node choose the last interval.
  Interval get_sample_interval(double x) const override
  {
      if (samples.size() < 2 || x < samples.front().x || x > samples.back().x) {
          throw std::out_of_range("Test query has no sample interval.");
      }
      for (std::size_t i = 0; i + 1 < samples.size(); ++i) {
          if (x < samples[i + 1].x || i + 2 == samples.size()) {
              return Interval{samples[i], samples[i + 1]};
          }
      }
      throw std::out_of_range("Test query has no sample interval.");
  }

  //! Expose the valid fixture through the production DataSet interface.
  std::size_t size() const override { return samples.size(); }
  DataPoint get_point(std::size_t index) const override { return samples.at(index); }
  Interval get_bounds() const override { return Interval{samples.front(), samples.back()}; }

    std::size_t interval_index(double x) const override {
        return DataSet::interval_index(x);
    }
    std::pair<std::size_t, std::size_t> sample_indices(Interval range) const override {
        return DataSet::sample_indices(range);
    }

  /* ------------------------------------------------------------------------ */
  /* Members                                                                  */
  /* ------------------------------------------------------------------------ */

private:
  //! Samples owned by this fixture; test objects must not outlive it.
  std::vector<DataPoint> samples;
};

/* -------------------------------------------------------------------------- */
#endif //TESTDATASETHEADERDEF
