#include "frontend/scanner.h"

Scanner::Scanner(const std::string_view source) : source(source) {}

char Scanner::advance() {
    return source[current++];
}

// peek() is now safe for string_view bounds
char Scanner::peek() const {
    if (isAtEnd()) return '\0';
    return source[current];
}

char Scanner::peekNext() const {
    if (current + 1 >= source.size()) return '\0';
    return source[current + 1];
}

bool Scanner::match(const char expected) {
    if (isAtEnd() || source[current] != expected) return false;
    current++;
    return true;
}

bool Scanner::isAlpha(const char c) {
    return std::isalpha(c) || c == '_';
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
                } else {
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

    if (isAtEnd()) return {TokenType::END_OF_FILE, start, 0, line};

    char c = advance();
    if (std::isdigit(c)) return number();
    if (isAlpha(c)) return identifier();

    switch (c) {
        case '(': return {TokenType::LEFT_PAREN, start, 1, line};
        case ')': return {TokenType::RIGHT_PAREN, start, 1, line};
        case '{': return {TokenType::LEFT_BRACE, start, 1, line};
        case '}': return {TokenType::RIGHT_BRACE, start, 1, line};
        case ';': return {TokenType::SEMICOLON, start, 1, line};
        case ',': return {TokenType::COMMA, start, 1, line};
        case '.': return {TokenType::DOT, start, 1, line};
        case '-': return {TokenType::MINUS, start, 1, line};
        case '+': return {TokenType::PLUS, start, 1, line};
        case '/': return {TokenType::SLASH, start, 1, line};
        case '*': return {TokenType::STAR, start, 1, line};
        case '!': return {match('=') ? TokenType::BANG_EQUAL : TokenType::BANG, start, current - start, line};
        case '=': return {match('=') ? TokenType::EQUAL_EQUAL : TokenType::EQUAL, start, current - start, line};
        case '<': return {match('=') ? TokenType::LESS_EQUAL : TokenType::LESS, start, current - start, line};
        case '>': return {match('=') ? TokenType::GREATER_EQUAL : TokenType::GREATER, start, current - start, line};
        case '"': return string();
    }

    return Token::errorToken(line, "Unexpected character.");
}

Token Scanner::string() {
    while (peek() != '"' && !isAtEnd()) {
        if (peek() == '\n') line++;
        advance();
    }

    if (isAtEnd()) return Token::errorToken(line, "Unterminated string.");

    advance(); // The closing quote
    return {TokenType::STRING, start, current - start, line};
}

Token Scanner::number() {
    while (std::isdigit(peek())) advance();

    if (peek() == '.' && std::isdigit(peekNext())) {
        advance();
        while (std::isdigit(peek())) advance();
    }

    return {TokenType::NUMBER, start, current - start, line};
}

Token Scanner::identifier() {
    while (std::isalnum(peek()) || peek() == '_') advance();
    return {identifierType(), start, current - start, line};
}

TokenType Scanner::identifierType() {
    switch (source[start]) {
        case 'a': return checkKeyword(1, 2, "nd", TokenType::AND);
        case 'c': return checkKeyword(1, 4, "lass", TokenType::CLASS);
        case 'e': return checkKeyword(1, 3, "lse", TokenType::ELSE);
        case 'i': return checkKeyword(1, 1, "f", TokenType::IF);
        case 'n': return checkKeyword(1, 2, "il", TokenType::NIL);
        case 'o': return checkKeyword(1, 1, "r", TokenType::OR);
        case 'p': return checkKeyword(1, 4, "rint", TokenType::PRINT);
        case 'r': return checkKeyword(1, 5, "eturn", TokenType::RETURN);
        case 's': return checkKeyword(1, 4, "uper", TokenType::SUPER);
        case 'v': return checkKeyword(1, 2, "ar", TokenType::VAR);
        case 'w': return checkKeyword(1, 4, "hile", TokenType::WHILE);
        case 'f':
            if (current - start > 1) {
                switch (source[start + 1]) {
                    case 'a': return checkKeyword(2, 3, "lse", TokenType::FALSE);
                    case 'o': return checkKeyword(2, 1, "r", TokenType::FOR);
                    case 'u': return checkKeyword(2, 1, "n", TokenType::FUN);
                    default: break;
                }
            }
            break;
        case 't':
            if (current - start > 1) {
                switch (source[start + 1]) {
                    case 'h': return checkKeyword(2, 2, "is", TokenType::THIS);
                    case 'r': return checkKeyword(2, 2, "ue", TokenType::TRUE);
                    default: break;
                }
            }
            break;
        default: break;
    }
    return TokenType::IDENTIFIER;
}

TokenType Scanner::checkKeyword(int offset, int length, const char* remaining, TokenType type) {
    if (current - start == offset + length &&
        source.substr(start + offset, length) == remaining) {
        return type;
    }
    return TokenType::IDENTIFIER;
}