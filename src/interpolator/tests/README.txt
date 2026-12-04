interpolator module tests

From the repository root:
    cmake -S src/interpolator/tests -B build/interpolator-tests
    cmake --build build/interpolator-tests
    ctest --test-dir build/interpolator-tests --output-on-failure

Run all cases directly:
    ./build/interpolator-tests/interpolator_tests

Run one case directly:
    ./build/interpolator-tests/interpolator_tests InterpolatorTest.reference_and_dispatch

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

Spline bounds tests verify that only selected samples build the curve. Queries
outside the first and last selected sample coordinates must throw out_of_range.
The selected final sample remains evaluable even if the dataset continues past it.
