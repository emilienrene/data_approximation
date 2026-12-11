#include "tests/data_loader_test.hh"
#include "tests/test_support.hh"

int main(int argc, char* argv[])
{
    return TestSupport::run(argc, argv, {
        {"DataLoaderTest.run", DataLoaderTest::run}
    });
}
