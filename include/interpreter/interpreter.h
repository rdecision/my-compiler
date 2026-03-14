#ifndef VM_INTERPRETER_H
#define VM_INTERPRETER_H
#include <string_view>
#include <core/virtualmachine.h>

enum class InterpretResult {
    INTERPRET_OK,
    INTERPRET_COMPILE_ERROR,
    INTERPRET_RUNTIME_ERROR
};

class Interpreter {
private:
    VirtualMachine vm;
public:
    [[nodiscard]] InterpretResult interpret(std::string_view source);
    [[nodiscard]] InterpretResult run();
    Interpreter(Chunk& chunk);
    void repl();
    Interpreter();
};


#endif //VM_INTERPRETER_H