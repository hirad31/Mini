#pragma once
#include "token.h"
#include <string>
#include <vector>
#include <unordered_map>

class Lexer {
public:
    Lexer(const std::string& source);
    std::vector<Token> tokenize();

private:
    std::string source;
    size_t pos;
    int line;
    int column;

    // Helper functions
    char peek() const;
    char peekNext() const;
    char advance();
    bool match(char expected);
    bool isAtEnd() const;
    void skipWhitespace();
    void skipComment();
    void skipBlockComment();

    // Token readers
    Token readNumber();
    Token readString(char quote);
    Token readMultiLineString();
    Token readFString();
    Token readIdentifier();

    // Utility
    bool isDigit(char c) const;
    bool isAlpha(char c) const;
    bool isAlphaNumeric(char c) const;

    // Keyword lookup
    std::unordered_map<std::string, TokenType> keywords;

    void initKeywords();
};