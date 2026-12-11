/// @file src/basis/tests/basis_test.cc
/* -------------------------------------------------------------------------- */
#include "basis/tests/basis_test.hh"

/* -------------------------------------------------------------------------- */

void BasisTest::reference_and_dispatch() {
    TestDataSet data{{0, 4}, {1, 7}};
    bool destroyed = false;
    BasisProbe probe(data, destroyed);
    assert(probe.dataset_address() == &data);
    Basis& base = probe;
    TestSupport::vector_near(base.evaluate_basis(0.5), {4.5});
}

/* -------------------------------------------------------------------------- */

void BasisTest::virtual_destruction() {
    TestDataSet data{{0, 4}, {1, 7}};
    bool destroyed = false;
    Basis* base = new BasisProbe(data, destroyed);
    delete base;
    assert(destroyed);
}

/* -------------------------------------------------------------------------- */

BasisProbe::BasisProbe(DataSet& data, bool& destroyed)
    : Basis(data), destroyed(destroyed) {}

/* -------------------------------------------------------------------------- */

BasisProbe::~BasisProbe() { destroyed = true; }

/* -------------------------------------------------------------------------- */

std::vector<double> BasisProbe::evaluate_basis(double x) {
    return {dataSet.get_point(0).y() + x};
}

/* -------------------------------------------------------------------------- */

const DataSet* BasisProbe::dataset_address() const { return &dataSet; }

/* -------------------------------------------------------------------------- */
