#include "record_parser/tests/binary_parser_test.hh"
#include "record_parser/binary_parser.hh"
#include "tests/test_support.hh"
#include "types/spline_polynomial.hh"
#include "types/spline_row.hh"
#include "record_parser/c_s_v_parser.hh"
#include "record_parser/white_space_parser.hh"
#include <sstream>
#include <limits>
#include <type_traits>
#include "streamable/temporary_directory.hh"
#include <utility>

namespace {
class PositiveRecord : public Record<1> {
public:
    explicit PositiveRecord(const Fields& fields) : Record<1>(fields) { validate(); }

    void validate() const override {
        Record<1>::validate();
        if (data()[0] <= 0) throw std::invalid_argument("Expected a positive field");
    }
};
}

void BinaryParserTest::run() {
    static_assert(std::is_same_v<decltype(std::declval<SplineRow&>().data()), const double*>);
    std::istringstream signedFields("1\n-1\n");
    CSVParser<PositiveRecord> positive(signedFields);
    assert(positive.readNext()->data()[0] == 1);
    TestSupport::throws<std::runtime_error>([&] { positive.readNext(); });
    const double infinity = std::numeric_limits<double>::infinity();
    std::istringstream nonfinite(std::string(reinterpret_cast<const char*>(&infinity), sizeof(double)));
    BinaryParser<PositiveRecord> finite(nonfinite);
    TestSupport::throws<std::invalid_argument>([&] { finite.readNext(); });
    TestSupport::throws<std::invalid_argument>([&] { SplinePolynomial invalid({0, 1, infinity, 0}); });
    TestSupport::throws<std::invalid_argument>([&] { SplineRow invalid({0, 1, 2, infinity, 0, 0}); });

    double record[] = {-1.5, 2.75};
    std::istringstream input(std::string(reinterpret_cast<const char*>(record), sizeof(record)));
    BinaryParser<ScalarDataPoint> parser(input);
    auto point = parser.readNext();
    assert(point && point->x() == -1.5 && point->y() == 2.75 && !parser.readNext());
    std::istringstream truncated("abc");
    parser.begin(truncated);
    TestSupport::throws<std::runtime_error>([&] { parser.readNext(); });

    const SplinePolynomial expected{{1, -2, 3, 4}};
    std::istringstream bytes(std::string(reinterpret_cast<const char*>(expected.data()), SplinePolynomial::num_elements * sizeof(double)));
    BinaryParser<SplinePolynomial> polynomials(bytes);
    const auto decoded = polynomials.readNext();
    assert(decoded && TestSupport::same_fields(*decoded, expected) && !polynomials.readNext());

    static_assert(!std::is_convertible_v<Record<2>*, Record<2>::Fields*>);
    static_assert(ScalarDataPoint::num_elements == 2 && SplinePolynomial::num_elements == 4 &&
                  SplineRow::num_elements == 6);
    const std::array<double, 6> equation{1, 2, 3, 4, 5, 6};
    std::istringstream rowBytes(std::string(reinterpret_cast<const char*>(equation.data()), sizeof(equation)));
    std::istringstream csv("1,2,3,4,5,6"), whitespace("1 2 3 4 5 6");
    BinaryParser<SplineRow> binaryRows(rowBytes);
    CSVParser<SplineRow> csvRows(csv);
    WhiteSpaceParser<SplineRow> whitespaceRows(whitespace);
    for (const auto& row : {binaryRows.readNext(), csvRows.readNext(), whitespaceRows.readNext()}) {
        assert(row && std::equal(equation.begin(), equation.end(), row->data()));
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


void BinaryParserTest::records() {
    static_assert(std::is_same_v<decltype(std::declval<ScalarDataPoint&>().data()), const double*>);
    static_assert(!std::is_convertible_v<ScalarDataPoint*, Record<2>*>);
    ScalarDataPoint::Fields coordinates{5, 6};
    ScalarDataPoint constructed(coordinates);
    coordinates[0] = std::numeric_limits<double>::quiet_NaN();
    assert(constructed.x() == 5 && constructed.y() == 6);
    TestSupport::throws<std::invalid_argument>([&] { ScalarDataPoint invalidPoint(coordinates); });

    auto tmp = scratch_files::create_directory(std::filesystem::temp_directory_path());
    auto path = *tmp / "records.bin";
    TestSupport::throws<std::runtime_error>([&] { BinaryParser<ScalarDataPoint> reader(path, sizeof(double)); });
    std::ofstream(path, std::ios::binary).put('x');
    TestSupport::throws<std::runtime_error>([&] { BinaryParser<ScalarDataPoint> reader(path, sizeof(double)); });
    double points[][2] = {{0, 3}, {1, 4}};
    std::ofstream(path, std::ios::binary).write(reinterpret_cast<const char*>(points), sizeof(points));
    BinaryParser<ScalarDataPoint> reader(path);
    assert(reader.record_count() == 2);
    ScalarDataPoint point;
    reader.read_records(1, 1, &point);
    assert(point.y() == 4 && reader.readNext()->y() == 3);
    TestSupport::throws<std::out_of_range>([&] { reader.read_records(2, 1, &point); });
    BinaryParser<ScalarDataPoint> wrongWidth(path, sizeof(double));
    TestSupport::throws<std::invalid_argument>([&] { wrongWidth.read_records(0, 1, &point); });
    auto corrupt = *tmp / "invalid.bin";
    double invalid[] = {1, std::numeric_limits<double>::quiet_NaN()};
    std::ofstream(corrupt, std::ios::binary).write(reinterpret_cast<const char*>(invalid), sizeof(invalid));
    BinaryParser<ScalarDataPoint> bad(corrupt);
    TestSupport::throws<std::invalid_argument>([&] { bad.read_records(0, 1, &point); });
    assert(point.x() == 1 && point.y() == 4);
    TestSupport::throws<std::invalid_argument>([&] { bad.readNext(); });
    std::istringstream empty;
    reader.begin(empty);
    assert(!reader.readNext());
    TestSupport::throws<std::logic_error>([&] { reader.read_records(0, 1, &point); });
}