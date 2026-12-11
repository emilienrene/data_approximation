#include "data_set/disk_data_set.hh"
#include "data_set/r_a_m_data_set.hh"
#include "record_parser/c_s_v_parser.hh"
#include "record_parser/white_space_parser.hh"
#include "streamable/temporary_directory.hh"
#include "tests/test_support.hh"

// Observe actual bulk reads while exercising the public dataset and stream interfaces.
class CountingDiskDataSet : public DiskDataSet {
public:
    using DiskDataSet::DiskDataSet;
    mutable std::size_t reads{}, lastFirst{}, lastKnots{};
    mutable const ScalarDataPoint* lastBuffer{};
    std::vector<ScalarDataPoint> read_intervals(std::size_t first, std::size_t count) const override {
        auto block = DiskDataSet::read_intervals(first, count);
        ++reads;
        lastFirst = first;
        lastKnots = block.size();
        lastBuffer = block.data();
        return block;
    }
};

int main() {
    auto tmp = scratch_files::create_directory(std::filesystem::temp_directory_path());
    auto csv = *tmp / "sorted.csv";
    std::ofstream(csv) << "0,0\n\n1,1\n2,4\n3,9\n";
    auto parser = std::make_unique<CSVParser<ScalarDataPoint>>(csv);
    RecordParser<ScalarDataPoint>& records = *parser;
    const ScalarDataPoint sample{1, 4};
    std::ostringstream encoded;
    records.write_records(encoded, &sample, 1);
    assert(encoded.str() == "1,4\n");
    records.seek_records(2);
    assert(records.readNext()->x() == 2);
    DiskDataSet native(std::move(parser), {{1,0},{3,0}}, 1);
    assert(native.size() == 3 && native.get_point(1).y() == 4);
    assert(native.chunk_streamer(1).back().x() == 2);
    std::istringstream source("1 1\n2 4");
    WhiteSpaceParser<ScalarDataPoint> spaces(source);
    RAMDataSet memory(spaces);
    assert(memory.size() == 2 && memory.get_point(1).y() == 4);
    auto path = *tmp / "points.bin";
    double points[][2] = {{0,0},{1,1},{2,4},{3,9},{4,16}};
    std::ofstream(path, std::ios::binary).write(reinterpret_cast<const char*>(points), sizeof(points));
    DiskDataSet disk(path.string(), {{1,0},{4,0}});
    Streamable<ScalarDataPoint>& stream = disk;
    auto first = stream.chunk_streamer(2);
    assert(disk.get_sample_interval(3).rightBound().x() == 4);
    auto last = stream.chunk_streamer(2);
    assert(first.size() == 3 && last.size() == 2 && first.back().x() == last.front().x());
    assert(stream.chunk_streamer().empty());
    disk.rewind();
    assert(stream.chunk_streamer(1).front().x() == 1);
    CountingDiskDataSet cached(path.string(), {{1,0},{4,0}}, 2);
    // Only knots 1..4 belong to this view. The first two intervals share knot 3.
    assert(cached.get_point(1).x() == 2 && cached.reads == 1);
    assert(cached.lastFirst == 0 && cached.lastKnots == 3);
    assert(cached.get_point(0).y() == 1 && cached.get_point(2).y() == 9);
    assert(cached.interval_index(1.5) == 0 && cached.interval_index(3) == 2);
    assert(cached.reads == 1);
    assert(cached.get_point(3).y() == 16 && cached.reads == 2);
    assert(cached.lastFirst == 2 && cached.lastKnots == 2);
    assert(cached.interval_index(4) == 2 && cached.reads == 2);
    TestSupport::throws<std::out_of_range>([&] { cached.get_point(4); });
    TestSupport::throws<std::out_of_range>([&] { cached.interval_index(0); });
    assert(cached.chunk_streamer(1).front().x() == 1);
    cached.get_point(3);
    assert(cached.chunk_streamer(1).front().x() == 2);
    CountingDiskDataSet transfer(path.string(), {{0,0},{4,0}}, 2);
    assert(transfer.get_point(1).x() == 1);
    const auto lookupBuffer = transfer.lastBuffer;
    auto owned = transfer.read_intervals(0, 2);
    assert(owned.data() == lookupBuffer && owned.size() == 3);
    owned[1] = ScalarDataPoint{owned[1].x(), -1};
    assert(transfer.get_point(1).y() == 1);
    auto overlapping = transfer.read_intervals(1, 1);
    assert(overlapping.front().x() == 1 && overlapping.back().x() == 2);
    assert(transfer.chunk_streamer(1).front().x() == 0);
    TestSupport::throws<std::invalid_argument>([&] { DiskDataSet invalid(path.string(), {{1,0},{4,0}}, 0); });
    DiskDataSet empty(path.string(), {{8,0},{9,0}}, 1);
    TestSupport::throws<std::out_of_range>([&] { empty.get_point(0); });
    DiskDataSet single(path.string(), {{2,0},{2,0}});
    assert(single.get_sample_interval(2).rightBound().y() == 4 && single.chunk_streamer().empty());
}
