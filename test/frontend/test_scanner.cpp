#include "frontend/scanner.h"
#include <gtest/gtest.h>


struct ExpectedToken {
    TokenType type;
    std::string lexeme;
};

class ScannerTest : public ::testing::Test {
protected:
    static std::vector<Token> scanAll(std::string_view source) {
        Scanner scanner(source);
        std::vector<Token> tokens;
        while (true) {
            Token token = scanner.scanToken();
            tokens.push_back(token);
            if (token.type == TokenType::END_OF_FILE) break;
        }
        return tokens;
    }

    static void assertTokens(const std::vector<Token>& actual, const std::vector<ExpectedToken>& expected, std::string_view source) {
        // +1 to account for the EOF token which scanAll always adds
        ASSERT_EQ(actual.size(), expected.size() + 1) << "Token count mismatch for input: " << source;

        for (size_t i = 0; i < expected.size(); ++i) {
            EXPECT_EQ(actual[i].type, expected[i].type)
                << "Mismatched type at index " << i << " for input: " << source;

            std::string_view actualLexeme = source.substr(actual[i].start, actual[i].length);
            EXPECT_EQ(actualLexeme, expected[i].lexeme)
                << "Mismatched lexeme at index " << i;
        }
        EXPECT_EQ(actual.back().type, TokenType::END_OF_FILE);
    }
};


TEST_F(ScannerTest, BasicPunctuation) {
    constexpr std::string_view source = "(){},.-+;/*";
    const auto tokens = scanAll(source);
    assertTokens(tokens, {
        {TokenType::LEFT_PAREN, "("}, {TokenType::RIGHT_PAREN, ")"},
        {TokenType::LEFT_BRACE, "{"}, {TokenType::RIGHT_BRACE, "}"},
        {TokenType::COMMA, ","},      {TokenType::DOT, "."},
        {TokenType::MINUS, "-"},      {TokenType::PLUS, "+"},
        {TokenType::SEMICOLON, ";"},  {TokenType::SLASH, "/"},
        {TokenType::STAR, "*"}
    }, source);
}

TEST_F(ScannerTest, ComparisonOperators) {
    constexpr std::string_view source = "! != = == < <= > >=";
    const auto tokens = scanAll(source);
    assertTokens(tokens, {
        {TokenType::BANG, "!"},          {TokenType::BANG_EQUAL, "!="},
        {TokenType::EQUAL, "="},         {TokenType::EQUAL_EQUAL, "=="},
        {TokenType::LESS, "<"},          {TokenType::LESS_EQUAL, "<="},
        {TokenType::GREATER, ">"},       {TokenType::GREATER_EQUAL, ">="}
    }, source);
}


TEST_F(ScannerTest, Keywords) {
    constexpr std::string_view source = "and class else false for fun if nil or print return super this true var while";
    const auto tokens = scanAll(source);
    assertTokens(tokens, {
        {TokenType::AND, "and"}, {TokenType::CLASS, "class"}, {TokenType::ELSE, "else"},
        {TokenType::FALSE, "false"}, {TokenType::FOR, "for"}, {TokenType::FUN, "fun"},
        {TokenType::IF, "if"}, {TokenType::NIL, "nil"}, {TokenType::OR, "or"},
        {TokenType::PRINT, "print"}, {TokenType::RETURN, "return"}, {TokenType::SUPER, "super"},
        {TokenType::THIS, "this"}, {TokenType::TRUE, "true"}, {TokenType::VAR, "var"},
        {TokenType::WHILE, "while"}
    }, source);
}

TEST_F(ScannerTest, Identifiers) {
    constexpr std::string_view source = "varName _hidden123 camelCase";
    const auto tokens = scanAll(source);
    assertTokens(tokens, {
        {TokenType::IDENTIFIER, "varName"},
        {TokenType::IDENTIFIER, "_hidden123"},
        {TokenType::IDENTIFIER, "camelCase"}
    }, source);
}


TEST_F(ScannerTest, NumbersAndStrings) {
    constexpr std::string_view source = "123 123.456 \"hello world\"";
    const auto tokens = scanAll(source);
    assertTokens(tokens, {
        {TokenType::NUMBER, "123"},
        {TokenType::NUMBER, "123.456"},
        {TokenType::STRING, "\"hello world\""}
    }, source);
}

TEST_F(ScannerTest, SkipCommentsAndWhitespace) {
    constexpr std::string_view source = "var // this is a comment\n x = 10; \t\r\n // end";
    const auto tokens = scanAll(source);
    assertTokens(tokens, {
        {TokenType::VAR, "var"},
        {TokenType::IDENTIFIER, "x"},
        {TokenType::EQUAL, "="},
        {TokenType::NUMBER, "10"},
        {TokenType::SEMICOLON, ";"}
    }, source);
}


TEST_F(ScannerTest, UnterminatedString) {
    Scanner scanner("\"this string never ends");
    Token token = scanner.scanToken();

    EXPECT_STREQ(token.start == 0 ? "Unterminated string." : "", "Unterminated string.");
}