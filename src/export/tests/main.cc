#include "export/tests/dump_test.hh"
#include "tests/test_support.hh"

int main(int argc, char* argv[])
{
    return TestSupport::run(argc, argv, {
        {"DumpTest.run", DumpTest::run}
    });
}
