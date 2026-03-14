#ifndef VM_SCANNER_H
#define VM_SCANNER_H

#include <string_view>
#include "token.h"

class Scanner {
    size_t start = 0;
    size_t end = 0;
    size_t line = 1;
    size_t current = 0;
    std::string_view source;

    bool isAtEnd() const {return current >= source.size();}
    char advance();
    bool match(char expected);
    bool isAlpha(char c);
    char peek() const;
    char peekNext();
    void skipWhitespace();


    // grammar
    Token identifier();
    Token string();


    TokenType identifierType();
public:
    Scanner(std::string_view source);
    void scan();
    Token scanToken(); /// TODO needs to be made private

};


#endif //VM_SCANNER_H