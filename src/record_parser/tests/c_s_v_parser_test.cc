#include "record_parser/tests/c_s_v_parser_test.hh"
#include "record_parser/c_s_v_parser.hh"
#include "tests/test_support.hh"
#include "types/spline_polynomial.hh"
#include <sstream>
#include "record_parser/white_space_parser.hh"
#include "types/spline_row.hh"
#include "streamable/temporary_directory.hh"

template<class Parser>
static void check_equation_blocks(const std::filesystem::path& path) {
    std::vector<SplineRow> rows;
    for (int i = 0; i < 1030; ++i)
        rows.emplace_back(SplineRow::Fields{double(i), 1.0 / (i + 1), 0, 3, 4, 5});
    {
        std::ofstream output(path);
        Parser::write_records(output, rows.data(), 1000);
        output << "\n";
        Parser::write_records(output, rows.data() + 1000, 30);
    }
    Parser parser(path);
    assert(parser.record_count() == rows.size());
    assert(TestSupport::same_fields(*parser.readNext(), rows[0]));
    for (auto end = rows.size(); end > 0;) {
        const auto count = std::min<std::size_t>(7, end);
        end -= count;
        SplineRow block[7];
        parser.read_records(end, count, block);
        for (std::size_t j = 0; j < count; ++j)
            assert(TestSupport::same_fields(block[j], rows[end + j]));
    }
    assert(TestSupport::same_fields(*parser.readNext(), rows[1]));
    TestSupport::throws<std::out_of_range>([&] { parser.read_records(rows.size(), 1, rows.data()); });
    std::istringstream live;
    parser.begin(live);
    TestSupport::throws<std::logic_error>([&] { parser.record_count(); });
}

void CSVParserTest::run() {
    auto tmp = scratch_files::create_directory(std::filesystem::temp_directory_path());
    check_equation_blocks<CSVParser<SplineRow>>(*tmp / "rows.csv");
    check_equation_blocks<WhiteSpaceParser<SplineRow>>(*tmp / "rows.txt");
    std::istringstream input("\n2 , -3\r\n");
    CSVParser<ScalarDataPoint> concrete(input);
    RecordParser<ScalarDataPoint>& parser = concrete;
    auto point = parser.readNext();
    assert(point && point->x() == 2 && point->y() == -3);
    assert(!parser.readNext());
    std::istringstream malformed("2 3");
    parser.begin(malformed);
    try {
        parser.readNext();
        assert(false);
    } catch (const std::runtime_error& e) {
        assert(std::string(e.what()) == "Invalid record on line 1");
    }

    std::istringstream coefficients("1,-2,3,4");
    CSVParser<SplinePolynomial> polynomials(coefficients);
    RecordParser<SplinePolynomial>& records = polynomials;
    const SplinePolynomial expected{{1, -2, 3, 4}};
    const auto decoded = records.readNext();
    assert(decoded && TestSupport::same_fields(*decoded, expected) && !records.readNext());
}