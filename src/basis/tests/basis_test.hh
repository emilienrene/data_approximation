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
    BasisProbe(DataSet& data, bool& destroyed);
    ~BasisProbe() override;
    std::vector<double> evaluate_basis(double x) override;
    const DataSet* dataset_address() const;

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
  static void reference_and_dispatch();

  //! Destroy a derived basis safely through a base pointer.
  static void virtual_destruction();
};

/* -------------------------------------------------------------------------- */
#endif //BASISTESTHEADERDEF
