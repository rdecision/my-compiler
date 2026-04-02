#include "test_chunk.h"
#include "gtest/gtest.h"

TEST(Chunk, DefaultConstructedIsEmpty) {
    Chunk chunk;
    EXPECT_EQ(chunk.getChunkSize(), 0);
}

TEST(Chunk, WriteChunkWorksForSimpleOp) {
    Chunk chunk;
    chunk.writeChunk(OP_RETURN, 123);
    ASSERT_EQ(chunk.readChunk(0), OP_RETURN);
}

TEST(Chunk, WriteChunkWorksForConstOp) {
    Chunk chunk;
    size_t constant = chunk.addConstant(1.2);
    chunk.writeChunk(OP_CONSTANT, 123);
    chunk.writeChunk(constant, 123);
    ASSERT_EQ(chunk.readChunk(0), OP_CONSTANT);
    ASSERT_EQ(constant, 0);
}

TEST(Chunk, AddConstantStoresAndReturnsCorrectIndex) {
    Chunk chunk;

    size_t first = chunk.addConstant(3.14);
    size_t second = chunk.addConstant(2.71);

    EXPECT_EQ(first, 0);
    EXPECT_EQ(second, 1);
    EXPECT_DOUBLE_EQ(chunk.readConstant(0), 3.14);
    EXPECT_DOUBLE_EQ(chunk.readConstant(1), 2.71);
}

TEST(Chunk, GetLineTracksRepeatedLines) {
    Chunk chunk;
    chunk.writeChunk(OP_RETURN, 10);
    chunk.writeChunk(OP_ADD, 10);
    chunk.writeChunk(OP_SUBTRACT, 11);
    chunk.writeChunk(OP_MULTIPLY, 11);
    chunk.writeChunk(OP_DIVIDE, 11);

    EXPECT_EQ(chunk.getLine(0), 10);
    EXPECT_EQ(chunk.getLine(1), 10);
    EXPECT_EQ(chunk.getLine(2), 11);
    EXPECT_EQ(chunk.getLine(3), 11);
    EXPECT_EQ(chunk.getLine(4), 11);
}

TEST(Chunk, GetCodeReturnsUnderlyingBuffer) {
    Chunk chunk;
    chunk.writeChunk(OP_RETURN, 123);
    chunk.writeChunk(OP_NEGATE, 124);

    const std::uint8_t* code = chunk.getCode();
    ASSERT_NE(code, nullptr);
    EXPECT_EQ(code[0], OP_RETURN);
    EXPECT_EQ(code[1], OP_NEGATE);
}

TEST(Chunk, ReadChunkOutOfRangeThrows) {
    Chunk chunk;

    EXPECT_THROW((void)chunk.readChunk(0), std::out_of_range);
}

TEST(Chunk, ReadConstantOutOfRangeThrows) {
    Chunk chunk;

    EXPECT_THROW((void)chunk.readConstant(0), std::out_of_range);
}