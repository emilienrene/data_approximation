/// @file src/export/tests/dump_test.cpp
/* -------------------------------------------------------------------------- */
#include "export/dump.hh"
#include "export/c_s_v_dump.hh"
#include "streamable/temporary_directory.hh"
#include <fstream>
#include "tests/test_support.hh"
#include <iomanip>
#include <limits>
#include <sstream>

namespace {
class Linear : public Interpolator {
public:
    void compute_coefficients() override {}
    void write_coefficients(std::ostream&) const override {}
    DataPoint compute(double x) override { return {x, x / 3.0}; }
};

class RecordingBuffer : public std::stringbuf {
public:
    std::vector<std::size_t> rowsPerWrite;
    std::size_t failOnWrite = 0;
    bool failOnFlush = false;
    std::size_t flushes = 0;

protected:
    std::streamsize xsputn(const char* bytes, std::streamsize count) override {
        rowsPerWrite.push_back(std::count(bytes, bytes + count, '\n'));
        if (rowsPerWrite.size() == failOnWrite) return 0;
        return std::stringbuf::xsputn(bytes, count);
    }
    int sync() override {
        ++flushes;
        return failOnFlush ? -1 : 0;
    }
};
}

/* -------------------------------------------------------------------------- */

int main() {
    Linear fit;
    auto temporary = scratch_files::create_directory(std::filesystem::temp_directory_path());
    auto path = *temporary / "samples.csv";
    CSVDump csv(fit, {{0, 0}, {3, 0}}, 3);
    csv.write(path.string());
    std::ifstream input(path);
    std::string contents((std::istreambuf_iterator<char>(input)), {});
    assert(contents == "x,y\n0,0\n3,1\n");
    TestSupport::throws<std::runtime_error>([&] { csv.write((*temporary / "missing" / "file.csv").string()); });
    Dump dump(fit, {{0, 0}, {2050, 0}}, 1);
    RecordingBuffer buffer;
    std::ostream output(&buffer);
    output << std::scientific << std::setfill('_') << std::setw(28);
    dump.write(output);

    std::ostringstream expected;
    expected << std::scientific << std::setfill('_') << std::setw(28)
             << std::setprecision(std::numeric_limits<double>::max_digits10);
    for (int i = 0; i <= 2050; ++i) {
        const auto p = fit.compute(i);
        expected << p.x() << ',' << p.y() << '\n';
    }
    assert(buffer.str() == expected.str());
    assert((buffer.rowsPerWrite == std::vector<std::size_t>{1024, 1024, 3}));
    assert(buffer.flushes == 1);

    for (std::size_t failedWrite : {1, 3}) {
        RecordingBuffer broken;
        broken.failOnWrite = failedWrite;
        std::ostream destination(&broken);
        TestSupport::throws<std::runtime_error>([&] { dump.write(destination); });
        assert(broken.rowsPerWrite.size() == failedWrite);
    }

    RecordingBuffer unflushable;
    unflushable.failOnFlush = true;
    std::ostream destination(&unflushable);
    Dump single(fit, {{1, 0}, {1, 0}}, 1);
    TestSupport::throws<std::runtime_error>([&] { single.write(destination); });
    assert((unflushable.rowsPerWrite == std::vector<std::size_t>{1}));
}

/* -------------------------------------------------------------------------- */
