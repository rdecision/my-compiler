#include "frontend/scanner.h"

Scanner::Scanner(const std::string_view source) : source(source) {
}

char Scanner::advance() {
    return source[current++];
}

bool Scanner::match(char expected) {
    if (isAtEnd()) return false;
    if (source[current] != expected) return false;
    current++;
    return true;
}

char Scanner::peek() const {
    return source[current];
}

char Scanner:peekNext() {
    if (isAtEnd()) return '\0';
    return source[current + 1];
}

bool Scanner::isAlpha(char c) {
  return (c >= 'a' && c <= 'z') ||
         (c >= 'A' && c <= 'Z') ||
          c == '_';
}

void Scanner::skipWhitespace() {
    while (true) {
        char c = peek();
        switch (c) {
            case ' ':
            case '\r':
            case '\t': advance(); break;
            case '\n': line++; advance(); break;
            case '/': 
                if (peekNext() == '/') {
                    while (peek() != '\n' && !isAtEnd()) advance();
                }
                else {
                    return;
                }
                break;
            default: return;
        }
    }
}

Token Scanner::scanToken() {
    skipWhitespace();
    start = current;
    if (isAtEnd()) return Token(TokenType::END_OF_FILE, start, current - start, line);

    char c = advance();

    switch (c) {
        case '(': return Token(TokenType::LEFT_PAREN, start, current - start, line);
        case ')': return Token(TokenType::RIGHT_PAREN, start, current - start, line);
        case '{': return Token(TokenType::LEFT_BRACE, start, current - start, line);
        case '}': return Token(TokenType::RIGHT_BRACE, start, current - start, line);
        case ';': return Token(TokenType::SEMICOLON, start, current - start, line);
        case ',': return Token(TokenType::COMMA, start, current - start, line);
        case '.': return Token(TokenType::DOT, start, current - start, line);
        case '-': return Token(TokenType::MINUS, start, current - start, line);
        case '+': return Token(TokenType::PLUS, start, current - start, line);
        case '/': return Token(TokenType::SLASH, start, current - start, line);
        case '*': return Token(TokenType::STAR, start, current - start, line);

        case '!': return Token(
            match('=') ? TokenType::BANG_EQUAL : TokenType::BANG, start, current - start, line);
        case '=': return Token(
            match('=') ? TokenType::EQUAL_EQUAL : TokenType::EQUAL, start, current - start, line);
        case '<': return Token(
            match('=') ? TokenType::LESS_EQUAL : TokenType::LESS, start, current - start, line);
        case '>': return Token(
            match('=') ? TokenType::GREATER_EQUAL : TokenType::GREATER, start, current - start, line);
    }

    return Token::errorToken(line, "Unexpected character.");

}
