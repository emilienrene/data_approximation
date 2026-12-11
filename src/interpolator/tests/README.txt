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
    *_test.hh: one test class file per production class; test methods are defined in .cc files.
    ../../tests/test_dataset.hh: known valid samples, independent of parser and storage implementations.
    ../../tests/test_support.hh: assertion comparisons and test selection.