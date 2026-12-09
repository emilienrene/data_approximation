/// @file src/point_parser/tests/white_space_parser_test.cpp
/* -------------------------------------------------------------------------- */
#include "point_parser/white_space_parser.hh"
#include "tests/test_support.hh"
#include <sstream>

/* -------------------------------------------------------------------------- */

int main() {
    std::istringstream input("\n2\t-3\r\n");
    WhiteSpaceParser concrete(input);
    PointParser& parser = concrete;
    auto point = parser.readNext();
    assert(point && point->x() == 2 && point->y() == -3);
    assert(!parser.readNext());
    std::istringstream malformed("2,3");
    parser.begin(malformed);
    try {
        parser.readNext();
        assert(false);
    } catch (const std::runtime_error& e) {
        assert(std::string(e.what()) == "Invalid point on line 1");
    }
}

/* -------------------------------------------------------------------------- */
