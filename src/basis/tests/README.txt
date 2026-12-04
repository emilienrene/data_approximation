basis module tests

From the repository root:
    cmake -S src/basis/tests -B build/basis-tests
    cmake --build build/basis-tests
    ctest --test-dir build/basis-tests --output-on-failure

Run all cases directly:
    ./build/basis-tests/basis_tests

Run one case directly:
    ./build/basis-tests/basis_tests BasisTest.reference_and_dispatch

Structure:
    main.cpp: one master main for the module.
    *_test.hh: one test class file per production class; definitions are inline.
    ../../tests/test_dataset.hh: known valid samples, independent of parser and storage implementations.
    ../../tests/test_support.hh: assertion comparisons and test selection.

The tests use the course's plain C++ assert approach, with floating-point tolerance.
Assertions remain enabled in Release builds. CTest runs each case separately so
one assertion failure does not hide the results of other cases.

Fixtures are already parsed, finite, distinct, and increasingly ordered.
At an interior knot, interval lookup chooses the interval to its right; at the
last knot it returns the final interval. This is the dependency contract, not a
test of DataSet's implementation. No malformed-input or parser tests are included.

Base-class behavior is tested using small derived test probes. The unfinished
base DataSet and Basis fallback methods are linked but never invoked. Their
existing missing-return warnings may appear during compilation.

Build this test directory directly. The root application CMake still refers to
second_order_derivative_ends.cc and is not needed to run these isolated tests.
