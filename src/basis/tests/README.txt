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