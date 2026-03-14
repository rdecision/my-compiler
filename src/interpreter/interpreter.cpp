#include "interpreter/interpreter.h"
#include "frontend/compiler.h"
#include "core/chunk.h"
#include "frontend/scanner.h"

#include <iostream>

Interpreter::Interpreter(Chunk& chunk) : vm(chunk) {
}

void Interpreter::repl() {
    std::string line;
    while (true) {
        std::cout << ">" << std::flush;

        if (!std::getline(std::cin, line)) {
            std::cout << '\n';
            break;
        }

        interpret(line);
    }

}
InterpretResult Interpreter::interpret(std::string_view source) {
    return InterpretResult::INTERPRET_OK;
}