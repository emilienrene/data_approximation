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
    /**
     * Construct a probe for dispatch and lifetime tests.
     *
     * @param data Borrowed fixture.
     * @param[out] destroyed Flag set on destruction.
     */
    BasisProbe(DataSet<>& data, bool& destroyed);
    /// Set the destruction flag.
    ~BasisProbe() override;
    /**
     * Evaluate the probe function.
     *
     * @param x Test coordinate.
     * @return A single weight equal to the first ordinate plus x.
     */
    std::vector<double> evaluate_basis(double x) override;
    /**
     * Expose the borrowed dataset for identity checks.
     *
     * @return Address of the dataset passed at construction.
     */
    const DataSet<>* dataset_address() const;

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
