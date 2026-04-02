#include "core/chunk.h"
#include "core/virtualmachine.h"
#include "debugger/debugger.h"
#include "interpreter/interpreter.h"
#include "frontend/file_io.h"
#include <iostream>

int main(int argc, const char* argv[]) {
    Chunk chunk;
    Interpreter i = Interpreter(chunk);
    const std::string_view code = file_io::readFile("../test.lox");
    i.interpret(code);
    if (argc == 1) {
        std::cout << "Hello World!\n";
    } else if (argc == 2) {
    } else {
        std::cerr << "Usage: clox [path]\n";
    }

    Chunk chunk2;
    auto constant = chunk2.addConstant(1.2);
    chunk2.writeChunk(OP_CONSTANT, constant);
    chunk2.writeChunk(constant, 123);

    VirtualMachine vm2 = VirtualMachine(chunk2);
    vm2.run();


    return 0;
}

// test