#include "point_parser/binary_parser.hh"
#include "tests/test_support.hh"
#include "types/spline_polynomial.hh"
#include "types/spline_row.hh"
#include "point_parser/c_s_v_parser.hh"
#include "point_parser/white_space_parser.hh"
#include <sstream>

int main() {
    double record[] = {-1.5, 2.75};
    std::istringstream input(std::string(reinterpret_cast<const char*>(record), sizeof(record)));
    BinaryParser<ScalarDataPoint> parser(input);
    auto point = parser.readNext();
    assert(point && point->x() == -1.5 && point->y() == 2.75 && !parser.readNext());
    std::istringstream truncated("abc");
    parser.begin(truncated);
    TestSupport::throws<std::runtime_error>([&] { parser.readNext(); });

    const SplinePolynomial expected{1, -2, 3, 4};
    std::istringstream bytes(std::string(reinterpret_cast<const char*>(expected.data()), sizeof(expected)));
    BinaryParser<SplinePolynomial> polynomials(bytes);
    assert(polynomials.readNext() == expected && !polynomials.readNext());

    static_assert(ScalarDataPoint::num_elements == 2 && SplinePolynomial::num_elements == 4 &&
                  SplineRow::num_elements == 6);
    const std::array<double, 6> equation{1, 2, 3, 4, 5, 6};
    std::istringstream rowBytes(std::string(reinterpret_cast<const char*>(equation.data()), sizeof(equation)));
    std::istringstream csv("1,2,3,4,5,6"), whitespace("1 2 3 4 5 6");
    BinaryParser<SplineRow> binaryRows(rowBytes);
    CSVParser<SplineRow> csvRows(csv);
    WhiteSpaceParser<SplineRow> whitespaceRows(whitespace);
    for (const auto& row : {binaryRows.readNext(), csvRows.readNext(), whitespaceRows.readNext()}) {
        assert(row && *row == equation);
    }

    using MultiPoint = DataPoint<2, 3>;
    static_assert(MultiPoint::num_elements == 5);
    const MultiPoint::Fields fields{2, 3, 5, 7, 11};
    std::istringstream multiCsv("2,3,5,7,11"), multiWhitespace("2 3 5 7 11");
    std::istringstream multiBytes(std::string(reinterpret_cast<const char*>(fields.data()), sizeof(fields)));
    CSVParser<MultiPoint> multiCsvParser(multiCsv);
    WhiteSpaceParser<MultiPoint> multiWhitespaceParser(multiWhitespace);
    BinaryParser<MultiPoint> multiBinaryParser(multiBytes);
    for (const auto& point : {multiCsvParser.readNext(), multiWhitespaceParser.readNext(),
                              multiBinaryParser.readNext()}) {
        assert(point && point->input(0) == 2 && point->input(1) == 3);
        assert(point->output(0) == 5 && point->output(1) == 7 && point->output(2) == 11);
        TestSupport::throws<std::out_of_range>([&] { point->input(2); });
        TestSupport::throws<std::out_of_range>([&] { point->output(3); });
    }
}
