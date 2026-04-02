#include "frontend/compiler.h"
#include <iostream>

bool Compiler::compile(std::string_view source, Chunk& chunk) {
    scanner = Scanner(source);
    size_t line = -1;
    while (true) {
        Token token = scanner.scanToken();
        if (token.line != line) {
            std::printf("%4lu ", token.line);
            line = token.line;
        }
        else {
            std::printf("    | ");
        }
        std::string_view lexeme(&source[token.start], token.length);
        std::cout << lexeme;

        if (token.type == TokenType::END_OF_FILE) break;
    }
    return false;
}
