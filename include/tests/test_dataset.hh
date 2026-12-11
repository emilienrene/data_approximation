/// @file tests/test_dataset.hh
#ifndef TESTDATASETHEADERDEF
#define TESTDATASETHEADERDEF

/* -------------------------------------------------------------------------- */
#include "data_set/data_set.hh"

#include <cassert>
#include <initializer_list>
#include <stdexcept>
#include <vector>

/**
 * A test double supplying already parsed, finite, strictly increasing samples.
 */

class TestDataSet : public DataSet<>
{

  /* ------------------------------------------------------------------------ */
  /* Methods                                                                  */
  /* ------------------------------------------------------------------------ */

public:
  /**
   * Store known valid samples without invoking a parser or storage backend.
   *
   * @param points Finite samples in strictly increasing x order.
   */
  TestDataSet(std::initializer_list<ScalarDataPoint> points);

  /**
   * At an interior node choose its right interval; at the final node choose the last interval.
   *
   * @param x Coordinate in the fixture domain.
   * @return Adjacent samples bracketing x.
   * @throws std::out_of_range For fewer than two samples or an out-of-domain query.
   */
  Interval<> get_sample_interval(double x) const override;

  /// @copydoc DataSet::size
  std::size_t size() const override;
  /// @copydoc DataSet::get_point
  ScalarDataPoint get_point(std::size_t index) const override;
    /// @copydoc DataSet::read_intervals
    std::vector<ScalarDataPoint> read_intervals(std::size_t first, std::size_t count) const override;
  /**
   * Read the extent of a nonempty fixture.
   *
   * @return First and last sample.
   */
  Interval<> get_bounds() const override;

    /// @copydoc DataSet::interval_index
    std::size_t interval_index(double x) const override;
    /// @copydoc DataSet::sample_indices
    std::pair<std::size_t, std::size_t> sample_indices(Interval<> range) const override;

  /* ------------------------------------------------------------------------ */
  /* Members                                                                  */
  /* ------------------------------------------------------------------------ */

private:
  //! Samples owned by this fixture; test objects must not outlive it.
  std::vector<ScalarDataPoint> samples;
};

/* -------------------------------------------------------------------------- */
#endif //TESTDATASETHEADERDEF
