/// @file src/tests/test_support.cc
/* -------------------------------------------------------------------------- */
#include "tests/test_support.hh"

/* -------------------------------------------------------------------------- */

int TestSupport::run(int argc, char* argv[],
                 const std::vector<std::pair<std::string, void (*)()>>& cases) {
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

/* -------------------------------------------------------------------------- */

void TestSupport::near(double actual, double expected, double tolerance) {
    bool matches = std::isfinite(actual) && std::isfinite(expected)
        && std::abs(actual - expected) <= tolerance * std::max(1.0, std::abs(expected));
    if (!matches) {
        std::cerr << "Expected " << expected << ", received " << actual << '\n';
    }
    assert(matches);
}

/* -------------------------------------------------------------------------- */

void TestSupport::vector_near(const std::vector<double>& actual,
                          const std::vector<double>& expected) {
    assert(actual.size() == expected.size());
    for (std::size_t i = 0; i < actual.size(); ++i) {
        near(actual[i], expected[i]);
    }
}

/* -------------------------------------------------------------------------- */
