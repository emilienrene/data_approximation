/// @file src/tests/test_support_templates.cc
#ifndef TESTSUPPORTTEMPLATESDEF
#define TESTSUPPORTTEMPLATESDEF
/* -------------------------------------------------------------------------- */
#include "tests/test_support.hh"

template<class Exception, class Operation>

/* -------------------------------------------------------------------------- */

void TestSupport::throws(Operation operation) {
    try {
        operation();
    } catch (const Exception&) {
        return;
    }
    throw std::runtime_error("Expected an exception");
}

#endif // TESTSUPPORTTEMPLATESDEF

/* -------------------------------------------------------------------------- */
