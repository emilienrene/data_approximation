/// @file tests/test_support.hh
#ifndef TESTSUPPORTHEADERDEF
#define TESTSUPPORTHEADERDEF

/* -------------------------------------------------------------------------- */
#include <algorithm>
#include <cassert>
#include <cmath>
#include <exception>
#include <iostream>
#include <string>
#include <stdexcept>
#include <utility>
#include <vector>

/**
 * Shared assertion helpers and a runner for the module test mains.
 */

class TestSupport
{

  /* ------------------------------------------------------------------------ */
  /* Methods                                                                  */
  /* ------------------------------------------------------------------------ */

public:
  /// Compare every numeric field of two records of the same type.
  template<class Record>
  static bool same_fields(const Record& left, const Record& right) {
    return std::equal(left.data(), left.data() + Record::num_elements, right.data());
  }

  /**
   * Require the operation to throw the expected exception type.
   *
   * @tparam Exception Expected exception type.
   * @tparam Operation Callable under test.
   * @param operation Operation invoked once by the assertion.
   */
  template<class Exception, class Operation>
  static void throws(Operation operation);

  /**
   * Compare floating-point results with absolute and relative tolerance.
   *
   * @param actual Observed value.
   * @param expected Reference value.
   * @param tolerance Maximum error scaled by the larger of one and the absolute reference value.
   */
  static void near(double actual, double expected, double tolerance = 1e-11);

  /**
   * Compare complete vectors, including the number and order of entries.
   *
   * @param actual Observed sequence.
   * @param expected Reference sequence in matching order.
   */
  static void vector_near(const std::vector<double>& actual,
                          const std::vector<double>& expected);

  /**
   * Run all cases, or the named case requested by CTest.
   *
   * @param argc Number of command-line arguments.
   * @param argv Program name and optional case name.
   * @param cases Named test functions to dispatch.
   * @return Zero on success, one on case failure, or two for invalid arguments or an unknown case.
   */
  static int run(int argc, char* argv[],
                 const std::vector<std::pair<std::string, void (*)()>>& cases);
};

/* -------------------------------------------------------------------------- */
#include "tests/test_support_templates.cc"

#endif //TESTSUPPORTHEADERDEF
