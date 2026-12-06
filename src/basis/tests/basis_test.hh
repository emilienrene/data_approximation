#ifndef BASISTESTHEADERDEF
#define BASISTESTHEADERDEF

/* -------------------------------------------------------------------------- */
#include "../../tests/test_dataset.hh"
#include "../../tests/test_support.hh"
#include "../basis.hh"

/**
 * Tests specific to Basis, using valid dataset fixtures.
 */

/**
 * Test-only specialization exposing the parent behavior under test.
 */

class BasisProbe : public Basis
{

  /* ------------------------------------------------------------------------ */
  /* Methods                                                                  */
  /* ------------------------------------------------------------------------ */

public:
    BasisProbe(DataSet& data, bool& destroyed) : Basis(data), destroyed(destroyed) {}
    ~BasisProbe() override { destroyed = true; }
    std::vector<double> evaluate_basis(double x) override
    {
        return {dataSet.get_point(0).y + x};
    }
    const DataSet* dataset_address() const { return &dataSet; }

  /* ------------------------------------------------------------------------ */
  /* Members                                                                  */
  /* ------------------------------------------------------------------------ */

private:
    bool& destroyed;
};

class BasisTest
{

  /* ------------------------------------------------------------------------ */
  /* Methods                                                                  */
  /* ------------------------------------------------------------------------ */

public:
  //! Keep the original dataset and dispatch through the base interface.
  static void reference_and_dispatch()
  {
      TestDataSet data{{0, 4}, {1, 7}};
      bool destroyed = false;
      BasisProbe probe(data, destroyed);
      assert(probe.dataset_address() == &data);
      Basis& base = probe;
      TestSupport::vector_near(base.evaluate_basis(0.5), {4.5});
  }

  //! Destroy a derived basis safely through a base pointer.
  static void virtual_destruction()
  {
      TestDataSet data{{0, 4}, {1, 7}};
      bool destroyed = false;
      Basis* base = new BasisProbe(data, destroyed);
      delete base;
      assert(destroyed);
  }
};

/* -------------------------------------------------------------------------- */
#endif //BASISTESTHEADERDEF
