#include <iostream>
#include <fstream>
#include "core/virtualmachine.h"
#ifdef DEBUG_TRACE_EXECUTION
#include "debugger/debugger.h"
#endif
#include "core/chunk.h"


VirtualMachine::VirtualMachine(Chunk& chunk) : currentChunk(chunk), ip(chunk.getCode()) {
    stackTop = stack.data();
}

/// TODO: investigate direct threaded code, jump table or computed goto

void VirtualMachine::run() {
    for (;;) {
#ifdef DEBUG_TRACE_EXECUTION
        printf("          ");
        for (Value* slot = stack.data(); slot < stackTop; slot++) {
            printf("[ ");
            debugger::printValue(*slot);
            printf(" ]");
        }
        printf("\n");
        debugger::disassembleInstruction(currentChunk, static_cast<int>(ip - currentChunk.getCode()));
#endif
        uint8_t instruction = readByte();
        switch (instruction) {
            case OP_RETURN: {
                debugger::printValue(pop());
                printf("\n");
                break;
            }
            case OP_CONSTANT: {
                const Value constant = readConstant();
                push(constant);
                break;
            }
            case OP_NEGATE: {
                push(-pop()); break;
            }
            case OP_ADD: {
                const double a = pop();
                const double b = pop();
                push (a + b);
                break;
            }
            case OP_SUBTRACT: {
                const double a = pop();
                const double b = pop();
                push (a - b);
                break;
            }
            case OP_MULTIPLY: {
                const double a = pop();
                const double b = pop();
                push (a * b);
                break;
            }
            case OP_DIVIDE: {
                const double a = pop();
                const double b = pop();
                push (a / b);
                break;
            }
        default: ;
        }
    }
}

