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
} // run length encoding

std::uint8_t Chunk::readChunk(const size_t index) const {
    return code.at(index);
}

Value Chunk::readConstant(const size_t index) const {
    return values.at(index);
}

size_t Chunk::getChunkSize() const {
    return code.size();
}

size_t Chunk::addConstant(const Value value) {
    values.push_back(value);
    return values.size() - 1;
}

std::uint64_t Chunk::getLine(const size_t index) const {
    std::uint64_t count = 0;

    for (const auto &[fst, snd]: lineRuns) {
        count += snd;
        if (index < count) {
            return fst;
        }
    }
    return -1;
}

const uint8_t* Chunk::getCode() const {
    return code.data();
}


