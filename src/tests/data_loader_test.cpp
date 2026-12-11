/// @file src/tests/data_loader_test.cpp
/* -------------------------------------------------------------------------- */
#include "data_loader.hh"
#include "data_set/disk_data_set.hh"
#include "streamable/temporary_directory.hh"
#include "tests/test_support.hh"
#include <fstream>
#include <iterator>

/* -------------------------------------------------------------------------- */

int main() {
    auto tmp = scratch_files::create_directory(std::filesystem::temp_directory_path());
    auto csv = *tmp / "points.csv";
    const std::string original = "2,4\n\n0,0\n3,9\n1,1\n";
    std::ofstream(csv) << original;
    DataLoader loader(csv, 1), again(csv, 4);
    assert(loader.binary_path() != again.binary_path());
    std::ifstream input(csv);
    assert(std::string(std::istreambuf_iterator<char>(input), {}) == original);

    Interval all{{0,0},{3,0}};
    auto disk = loader.get_spline_data(all);
    assert(dynamic_cast<DiskDataSet*>(disk.get()));
    for (std::size_t i = 0; i < 4; ++i) assert(disk->get_point(i).x() == i);
    auto ram = again.get_spline_data(all);
    assert(dynamic_cast<RAMDataSet*>(ram.get()));
    TestSupport::throws<std::length_error>([&] { loader.get_data(all); });
    auto slice = loader.get_spline_data({{0.5,0},{2.5,0}});
    assert(slice->size() == 2 && slice->get_bounds().rightBound().x() == 2);
    auto ramSlice = again.get_data({{0.5,0},{2.5,0}});
    assert(ramSlice->size() == 2 && ramSlice->get_point(0).x() == 1 && ramSlice->get_point(1).x() == 2);
    assert(loader.get_data({{4,0},{5,0}})->size() == 0);
    assert(loader.get_data({{1,0},{1,0}})->get_point(0).y() == 1);

    DataLoader binary(loader.binary_path(), 4);
    auto reloaded = binary.get_data(all);
    for (std::size_t i = 0; i < 4; ++i) assert(reloaded->get_point(i).y() == i*i);
    auto text = *tmp / "points.txt";
    std::ofstream(text) << "3 9\n1 1\n3 7\n";
    TestSupport::throws<std::invalid_argument>([&] { DataLoader duplicate(text, 1); });
    std::ofstream(text) << "1 2 unexpected\n";
    TestSupport::throws<std::runtime_error>([&] { DataLoader malformed(text); });
}

/* -------------------------------------------------------------------------- */
