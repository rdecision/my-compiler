#include "core/chunk.h"

#include <vector>
#include <utility>

Chunk::Chunk() = default;

void Chunk::writeChunk(const std::uint8_t byte, std::uint64_t line) {
    code.push_back(byte);
    if (!lineRuns.empty() && lineRuns.back().first == line) {
        lineRuns.back().second++;
        return;
    }
    lineRuns.emplace_back(line, 1);
}

std::uint8_t Chunk::readChunk(size_t index) const {
    return code.at(index);
}

Value Chunk::readConstant(size_t index) const {
    return values.at(index);
}

size_t Chunk::getChunkSize() const {
    return code.size();
}

size_t Chunk::addConstant(const Value value) {
    values.push_back(value);
    return values.size() - 1;
}

std::uint64_t Chunk::getLine(size_t index) const {
    std::uint64_t count = 0;

    for (auto const & lineRun: lineRuns) {
        count += lineRun.second;
        if (index < count) {
            return lineRun.first;
        }
    }
    return -1;
}

const uint8_t* Chunk::getCode() const {
    return code.data();
}


