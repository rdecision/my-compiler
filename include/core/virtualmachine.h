#ifndef VM_VIRTUAL_MACHINE_H
#define VM_VIRTUAL_MACHINE_H

#define DEBUG_TRACE_EXECUTION
#include <array>
#include "core/chunk.h"

constexpr int STACK_SIZE = 1024;

class VirtualMachine {
    Chunk& currentChunk; // can we guarantee that chunk outlives vm?
    const uint8_t* ip {}; /// TODO: check if vector indexing is faster?
    std::array<Value, STACK_SIZE> stack {}; /// TODO check if just using vector reduces binary size
    Value* stackTop {}; /// TODO check if this can be made smart
    // points past the last element

    uint8_t readByte() noexcept {return *ip++;} /// TODO check if macros or templates are faster
    Value readConstant() noexcept {return currentChunk.readConstant(readByte());}
public:
    [[nodiscard]] Value pop() noexcept {stackTop--; return *stackTop;}
    void push(Value value) noexcept {*stackTop = value; stackTop++;}
    VirtualMachine(Chunk& chunk);
    void run();
    [[nodiscard]] std::array<Value, STACK_SIZE> getStack() const noexcept {return stack;}
    VirtualMachine(const Chunk&&) = delete;
    VirtualMachine(Chunk&&) = delete;
};

#endif //VM_VIRTUAL_MACHINE_H