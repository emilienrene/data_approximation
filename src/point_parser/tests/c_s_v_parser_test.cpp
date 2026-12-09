/// @file src/point_parser/tests/c_s_v_parser_test.cpp
/* -------------------------------------------------------------------------- */
#include "point_parser/c_s_v_parser.hh"
#include "tests/test_support.hh"
#include <sstream>

/* -------------------------------------------------------------------------- */

int main() {
    std::istringstream input("\n2 , -3\r\n");
    CSVParser concrete(input);
    PointParser& parser = concrete;
    auto point = parser.readNext();
    assert(point && point->x() == 2 && point->y() == -3);
    assert(!parser.readNext());
    std::istringstream malformed("2 3");
    parser.begin(malformed);
    try {
        parser.readNext();
        assert(false);
    } catch (const std::runtime_error& e) {
        assert(std::string(e.what()) == "Invalid point on line 1");
    }
}

/* -------------------------------------------------------------------------- */
