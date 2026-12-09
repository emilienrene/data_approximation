/// @file src/point_parser/tests/binary_records_test.cpp
/* -------------------------------------------------------------------------- */
#include "point_parser/binary_parser.hh"
#include "streamable/temporary_directory.hh"
#include "tests/test_support.hh"
#include <limits>
#include <sstream>

/* -------------------------------------------------------------------------- */

int main() {
    auto tmp = scratch_files::create_directory(std::filesystem::temp_directory_path());
    auto path = *tmp / "records.bin";
    TestSupport::throws<std::runtime_error>([&] { BinaryParser reader(path, sizeof(double)); });
    std::ofstream(path, std::ios::binary).put('x');
    TestSupport::throws<std::runtime_error>([&] { BinaryParser reader(path, sizeof(double)); });
    DataPoint points[] = {{0, 3}, {1, 4}};
    std::ofstream(path, std::ios::binary).write(reinterpret_cast<const char*>(points), sizeof(points));
    BinaryParser reader(path);
    assert(reader.record_count() == 2);
    DataPoint point;
    reader.read_records(1, 1, &point);
    assert(point.y() == 4 && reader.readNext()->y() == 3);
    TestSupport::throws<std::out_of_range>([&] { reader.read_records(2, 1, &point); });
    double wrongSize;
    TestSupport::throws<std::invalid_argument>([&] { reader.read_records(0, 1, &wrongSize); });
    auto corrupt = *tmp / "invalid.bin";
    double invalid[] = {1, std::numeric_limits<double>::quiet_NaN()};
    std::ofstream(corrupt, std::ios::binary).write(reinterpret_cast<const char*>(invalid), sizeof(invalid));
    BinaryParser bad(corrupt);
    TestSupport::throws<std::invalid_argument>([&] { bad.read_records(0, 1, &point); });
    TestSupport::throws<std::invalid_argument>([&] { bad.readNext(); });
    std::istringstream empty;
    reader.begin(empty);
    assert(!reader.readNext());
    TestSupport::throws<std::logic_error>([&] { reader.read_records(0, 1, &point); });
}

/* -------------------------------------------------------------------------- */
