/// @file src/tests/spline_selection_test.cpp
/* -------------------------------------------------------------------------- */
#include "pipeline.hh"
#include "data_set/disk_data_set.hh"
#include "streamable/temporary_directory.hh"
#include "tests/test_support.hh"
#include <fstream>

/* -------------------------------------------------------------------------- */

int main() {
    auto temporary = scratch_files::create_directory(std::filesystem::temp_directory_path());
    auto path = *temporary / "selection.csv";
    std::ofstream(path) << "0,0\n1,1\n2,4\n3,9\n";
    DataLoader loader(path, 8);
    auto ram = loader.get_data({{0, 0}, {3, 0}});
    DiskDataSet disk(loader.binary_path().string(), {{0, 0}, {3, 0}}, 1);
    assert(!use_streaming_spline(StorageMode::ram, *ram, 1));
    assert(!use_streaming_spline(StorageMode::ram, disk, 1));
    assert(!use_streaming_spline(StorageMode::automatic, *ram, 1));
    assert(use_streaming_spline(StorageMode::automatic, disk, 1));
    assert(use_streaming_spline(StorageMode::disk, disk, 2));
    assert(!use_streaming_spline(StorageMode::disk, disk, 3));
    assert(!use_streaming_spline(StorageMode::disk, disk, 4));
    assert(!use_streaming_spline(StorageMode::automatic, disk, 3));
    TestSupport::throws<std::invalid_argument>([&] {
        use_streaming_spline(StorageMode::disk, disk, 0);
    });
}

/* -------------------------------------------------------------------------- */
