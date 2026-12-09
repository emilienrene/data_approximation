/// @file src/point_parser/tests/binary_parser_test.cpp
/* -------------------------------------------------------------------------- */
#include "point_parser/binary_parser.hh"
#include "tests/test_support.hh"
#include <sstream>

/* -------------------------------------------------------------------------- */

int main() {
    double record[] = {-1.5, 2.75};
    std::istringstream input(std::string(reinterpret_cast<const char*>(record), sizeof(record)));
    BinaryParser parser(input);
    auto point = parser.readNext();
    assert(point && point->x() == -1.5 && point->y() == 2.75 && !parser.readNext());
    std::istringstream truncated("abc");
    parser.begin(truncated);
    TestSupport::throws<std::runtime_error>([&] { parser.readNext(); });
}

/* -------------------------------------------------------------------------- */
