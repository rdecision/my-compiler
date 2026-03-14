#include "core/chunk.h"
#include "core/virtualmachine.h"
#include "debugger/debugger.h"
#include "interpreter/interpreter.h"
#include "frontend/file_io.h"
#include <iostream>



int main(int argc, const char* argv[]) {
    Chunk chunk;
    Interpreter i = Interpreter(chunk);
    std::string_view code = file_io::readFile("../test.lox");
    i.interpret(code);
    if (argc == 1) {
        std::cout << "Hello World!\n";
    } else if (argc == 2) {
    } else {
        std::cerr << "Usage: clox [path]\n";
    }
    return 0;
}

// test