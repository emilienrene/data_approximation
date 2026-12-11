#include "record_parser/tests/binary_parser_test.hh"
#include "record_parser/tests/c_s_v_parser_test.hh"
#include "record_parser/tests/white_space_parser_test.hh"
#include "tests/test_support.hh"

int main(int argc, char* argv[])
{
    return TestSupport::run(argc, argv, {
        {"BinaryParserTest.run", BinaryParserTest::run},
        {"CSVParserTest.run", CSVParserTest::run},
        {"WhiteSpaceParserTest.run", WhiteSpaceParserTest::run},
        {"BinaryParserTest.records", BinaryParserTest::records}
    });
}
