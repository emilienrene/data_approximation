#pragma once
#include <cstddef>
#include <vector>

// Each step returns at most count records. An empty result signals EOF.
template<class Record>
class Streamable {
public:
    virtual ~Streamable() = 0;
    virtual std::vector<Record> chunk_streamer(std::size_t count = 4096) = 0;
    virtual void rewind() = 0;
};

template<class Record>
Streamable<Record>::~Streamable() = default;
