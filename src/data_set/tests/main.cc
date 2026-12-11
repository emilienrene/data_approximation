#include "data_set/tests/ram_data_set_test.hh"
#include "data_set/tests/disk_data_set_test.hh"
#include "tests/test_support.hh"

int main(int argc, char* argv[])
{
    return TestSupport::run(argc, argv, {
        {"RAMDataSetTest.run", RAMDataSetTest::run},
        {"DiskDataSetTest.run", DiskDataSetTest::run}
    });
}
