#include "record_parser/tests/white_space_parser_test.hh"
#include "record_parser/white_space_parser.hh"
#include "tests/test_support.hh"
#include "types/spline_polynomial.hh"
#include <sstream>

void WhiteSpaceParserTest::run() {
    std::istringstream input("\n2\t-3\r\n");
    WhiteSpaceParser<ScalarDataPoint> concrete(input);
    RecordParser<ScalarDataPoint>& parser = concrete;
    auto point = parser.readNext();
    assert(point && point->x() == 2 && point->y() == -3);
    assert(!parser.readNext());
    std::istringstream malformed("2,3");
    parser.begin(malformed);
    try {
        parser.readNext();
        assert(false);
    } catch (const std::runtime_error& e) {
        assert(std::string(e.what()) == "Invalid record on line 1");
    }

    std::istringstream coefficients("1 -2 3 4");
    WhiteSpaceParser<SplinePolynomial> polynomials(coefficients);
    RecordParser<SplinePolynomial>& records = polynomials;
    const SplinePolynomial expected{{1, -2, 3, 4}};
    const auto decoded = records.readNext();
    assert(decoded && TestSupport::same_fields(*decoded, expected) && !records.readNext());
}