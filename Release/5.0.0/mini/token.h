#pragma once
#include <string>
#include <vector>
using namespace std;

enum class TokenType {
    // Literals
    NUMBER, STRING, IDENTIFIER,
    BOOL_TRUE, BOOL_FALSE, NULL_LIT,
    
    // Arithmetic
    PLUS, MINUS, STAR, SLASH, PERCENT, POWER,
    
    // Comparison
    EQUAL_EQUAL, NOT_EQUAL, LESS, GREATER, LESS_EQUAL, GREATER_EQUAL,
    
    // Logical
    AND_AND, OR_OR, NOT,
    
    // Special operators
    NULL_COALESCE,       // ??
    OPTIONAL_DOT,        // ?.
    SPREAD,              // ...
    RANGE,               // ..
    ARROW,               // =>
    QUESTION,            // ?
    COLON,               // :
    
    // Delimiters
    LEFT_PAREN, RIGHT_PAREN,
    LEFT_BRACE, RIGHT_BRACE,
    LEFT_BRACKET, RIGHT_BRACKET,
    COMMA, SEMICOLON, DOT,
    ARROW_RIGHT,                 // ->
    
    // Assignment
    EQUAL, PLUS_EQUAL, MINUS_EQUAL, STAR_EQUAL, SLASH_EQUAL,
    
    // Keywords
    LET, CONST, FUNC, RETURN,
    IF, ELSE, WHILE, FOR, IN,
    CLASS, EXTENDS, NEW, THIS, SUPER,
    TRY, CATCH, THROW,
    BREAK, CONTINUE,
    SWITCH, CASE, DEFAULT,
    IMPORT, EXPORT,
    ASYNC, AWAIT,
    
    // F-string
    FSTRING_START, FSTRING_TEXT, FSTRING_EXPR_START, FSTRING_EXPR_END, FSTRING_END,
    
    // Special
    NEWLINE, EOF_TOKEN,
};

struct Token {
    TokenType type;
    string value;
    int line;
    int column;
    
    Token() : type(TokenType::EOF_TOKEN), value(""), line(0), column(0) {}
    Token(TokenType t, const string& v, int l, int c) : type(t), value(v), line(l), column(c) {}
};

inline string tokenTypeName(TokenType type) {
    switch (type) {
        case TokenType::NUMBER: return "NUMBER";
        case TokenType::STRING: return "STRING";
        case TokenType::IDENTIFIER: return "IDENTIFIER";
        case TokenType::BOOL_TRUE: return "BOOL_TRUE";
        case TokenType::BOOL_FALSE: return "BOOL_FALSE";
        case TokenType::NULL_LIT: return "NULL_LIT";
        case TokenType::PLUS: return "PLUS";
        case TokenType::MINUS: return "MINUS";
        case TokenType::STAR: return "STAR";
        case TokenType::SLASH: return "SLASH";
        case TokenType::PERCENT: return "PERCENT";
        case TokenType::POWER: return "POWER";
        case TokenType::EQUAL_EQUAL: return "EQUAL_EQUAL";
        case TokenType::NOT_EQUAL: return "NOT_EQUAL";
        case TokenType::LESS: return "LESS";
        case TokenType::GREATER: return "GREATER";
        case TokenType::LESS_EQUAL: return "LESS_EQUAL";
        case TokenType::GREATER_EQUAL: return "GREATER_EQUAL";
        case TokenType::AND_AND: return "AND_AND";
        case TokenType::OR_OR: return "OR_OR";
        case TokenType::NOT: return "NOT";
        case TokenType::NULL_COALESCE: return "NULL_COALESCE";
        case TokenType::OPTIONAL_DOT: return "OPTIONAL_DOT";
        case TokenType::SPREAD: return "SPREAD";
        case TokenType::RANGE: return "RANGE";
        case TokenType::ARROW: return "ARROW";
        case TokenType::QUESTION: return "QUESTION";
        case TokenType::COLON: return "COLON";
        case TokenType::LEFT_PAREN: return "LEFT_PAREN";
        case TokenType::RIGHT_PAREN: return "RIGHT_PAREN";
        case TokenType::LEFT_BRACE: return "LEFT_BRACE";
        case TokenType::RIGHT_BRACE: return "RIGHT_BRACE";
        case TokenType::LEFT_BRACKET: return "LEFT_BRACKET";
        case TokenType::RIGHT_BRACKET: return "RIGHT_BRACKET";
        case TokenType::COMMA: return "COMMA";
        case TokenType::SEMICOLON: return "SEMICOLON";
        case TokenType::DOT: return "DOT";
        case TokenType::ARROW_RIGHT: return "ARROW_RIGHT";
        case TokenType::EQUAL: return "EQUAL";
        case TokenType::PLUS_EQUAL: return "PLUS_EQUAL";
        case TokenType::MINUS_EQUAL: return "MINUS_EQUAL";
        case TokenType::STAR_EQUAL: return "STAR_EQUAL";
        case TokenType::SLASH_EQUAL: return "SLASH_EQUAL";
        case TokenType::LET: return "LET";
        case TokenType::CONST: return "CONST";
        case TokenType::FUNC: return "FUNC";
        case TokenType::RETURN: return "RETURN";
        case TokenType::IF: return "IF";
        case TokenType::ELSE: return "ELSE";
        case TokenType::WHILE: return "WHILE";
        case TokenType::FOR: return "FOR";
        case TokenType::IN: return "IN";
        case TokenType::CLASS: return "CLASS";
        case TokenType::EXTENDS: return "EXTENDS";
        case TokenType::NEW: return "NEW";
        case TokenType::THIS: return "THIS";
        case TokenType::SUPER: return "SUPER";
        case TokenType::TRY: return "TRY";
        case TokenType::CATCH: return "CATCH";
        case TokenType::THROW: return "THROW";
        case TokenType::BREAK: return "BREAK";
        case TokenType::CONTINUE: return "CONTINUE";
        case TokenType::SWITCH: return "SWITCH";
        case TokenType::CASE: return "CASE";
        case TokenType::DEFAULT: return "DEFAULT";
        case TokenType::IMPORT: return "IMPORT";
        case TokenType::EXPORT: return "EXPORT";
        case TokenType::ASYNC: return "ASYNC";
        case TokenType::AWAIT: return "AWAIT";
        case TokenType::FSTRING_START: return "FSTRING_START";
        case TokenType::FSTRING_TEXT: return "FSTRING_TEXT";
        case TokenType::FSTRING_EXPR_START: return "FSTRING_EXPR_START";
        case TokenType::FSTRING_EXPR_END: return "FSTRING_EXPR_END";
        case TokenType::FSTRING_END: return "FSTRING_END";
        case TokenType::NEWLINE: return "NEWLINE";
        case TokenType::EOF_TOKEN: return "EOF_TOKEN";
    }
    return "UNKNOWN";
}
