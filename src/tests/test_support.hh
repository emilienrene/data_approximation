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
  //! Require the operation to throw the expected exception type.
  template<class Exception, class Operation>
  static void throws(Operation operation)
  {
      try {
          operation();
      } catch (const Exception&) {
          return;
      }
      throw std::runtime_error("Expected an exception");
  }

  //! Compare floating-point results with absolute and relative tolerance.
  static void near(double actual, double expected, double tolerance = 1e-11)
  {
      bool matches = std::isfinite(actual) && std::isfinite(expected)
          && std::abs(actual - expected) <= tolerance * std::max(1.0, std::abs(expected));
      if (!matches) {
          std::cerr << "Expected " << expected << ", received " << actual << '\n';
      }
      assert(matches);
  }

  //! Compare complete vectors, including the number and order of entries.
  static void vector_near(const std::vector<double>& actual,
                          const std::vector<double>& expected)
  {
      assert(actual.size() == expected.size());
      for (std::size_t i = 0; i < actual.size(); ++i) {
          near(actual[i], expected[i]);
      }
  }

  //! Run all cases, or the named case requested by CTest.
  static int run(int argc, char* argv[],
                 const std::vector<std::pair<std::string, void (*)()>>& cases)
  {
      if (argc > 2) {
          std::cerr << "Usage: " << argv[0] << " [case_name]\n";
          return 2;
      }
      bool found = false;
      int failures = 0;
      for (const auto& test : cases) {
          if (argc == 2 && test.first != argv[1]) {
              continue;
          }
          found = true;
          std::cout << "Running " << test.first << std::endl;
          try {
              test.second();
              std::cout << "PASS " << test.first << std::endl;
          } catch (const std::exception& error) {
              std::cerr << "FAIL " << test.first << ": " << error.what() << '\n';
              ++failures;
          }
      }
      if (!found) {
          std::cerr << "Unknown test case\n";
          return 2;
      }
      return failures == 0 ? 0 : 1;
  }
};

/* -------------------------------------------------------------------------- */
#endif //TESTSUPPORTHEADERDEF
