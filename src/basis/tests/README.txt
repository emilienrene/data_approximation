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
    *_test.hh: one test class file per production class; test methods are defined in .cc files.
    ../../tests/test_dataset.hh: known valid samples, independent of parser and storage implementations.
    ../../tests/test_support.hh: assertion comparisons and test selection.

The tests use the course's plain C++ assert approach, with floating-point tolerance.
Assertions remain enabled in Release builds. CTest runs each case separately so
one assertion failure does not hide the results of other cases.

Fixtures are already parsed, finite, distinct, and increasingly ordered.
At an interior knot, interval lookup chooses the interval to its right; at the
last knot it returns the final interval. This is the dependency contract, not a
test of DataSet's implementation. No malformed-input or parser tests are included.

Small derived probes test base-class behavior. Both the standalone module build
and the root CMake build link the out-of-line test implementations.
