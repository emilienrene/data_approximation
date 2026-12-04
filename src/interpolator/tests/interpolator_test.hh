#ifndef __INTERPOLATORTEST__HH__
#define __INTERPOLATORTEST__HH__

/* -------------------------------------------------------------------------- */
#include "../../tests/test_dataset.hh"
#include "../../tests/test_support.hh"
#include "../interpolator.hh"
#include <type_traits>

/**
 * Tests specific to Interpolator, using valid dataset fixtures.
 */

/**
 * Test-only specialization exposing the parent behavior under test.
 */

class InterpolatorProbe : public Interpolator
{

  /* ------------------------------------------------------------------------ */
  /* Methods                                                                  */
  /* ------------------------------------------------------------------------ */

public:
    InterpolatorProbe(DataSet& data, bool& destroyed) : Interpolator(data), destroyed(destroyed) {}
    ~InterpolatorProbe() override { destroyed = true; }
    DataPoint compute(double x) override { return DataPoint{x, dataSet.get_point(0).y}; }
    const DataSet* dataset_address() const { return &dataSet; }

  /* ------------------------------------------------------------------------ */
  /* Members                                                                  */
  /* ------------------------------------------------------------------------ */

private:
    bool& destroyed;
};

class InterpolatorTest
{

  /* ------------------------------------------------------------------------ */
  /* Methods                                                                  */
  /* ------------------------------------------------------------------------ */

public:
  //! Use the original dataset through the abstract parent interface.
  static void reference_and_dispatch()
  {
      static_assert(std::is_abstract<Interpolator>::value, "Interpolator must be abstract");
      TestDataSet data{{0, 8}, {1, 9}};
      bool destroyed = false;
      InterpolatorProbe probe(data, destroyed);
      assert(probe.dataset_address() == &data);
      Interpolator& base = probe;
      DataPoint value = base.compute(0.25);
      TestSupport::near(value.x, 0.25);
      TestSupport::near(value.y, 8);
  }

  //! Invoke the child destructor when destroying through the parent.
  static void virtual_destruction()
  {
      TestDataSet data{{0, 8}, {1, 9}};
      bool destroyed = false;
      Interpolator* base = new InterpolatorProbe(data, destroyed);
      delete base;
      assert(destroyed);
  }
};

/* -------------------------------------------------------------------------- */
#endif //__INTERPOLATORTEST__HH__
