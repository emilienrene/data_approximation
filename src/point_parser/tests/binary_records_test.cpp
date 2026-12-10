#include "point_parser/binary_parser.hh"
#include "streamable/temporary_directory.hh"
#include "tests/test_support.hh"
#include <limits>
#include <sstream>
#include <type_traits>
#include <utility>

int main() {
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
    ScalarDataPoint points[] = {{0, 3}, {1, 4}};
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
