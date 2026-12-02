#include "../lexer.h"
#include "../token.h"
#include <iostream>
#include <string>
#include <vector>
#include <cassert>

// Helper to get token types from source
std::vector<TokenType> getTokenTypes(const std::string& source) {
    Lexer lexer(source);
    std::vector<Token> tokens = lexer.tokenize();
    std::vector<TokenType> types;
    for (size_t i = 0; i < tokens.size(); i++) {
        types.push_back(tokens[i].type);
    }
    return types;
}

// Helper to get token values from source
std::vector<std::string> getTokenValues(const std::string& source) {
    Lexer lexer(source);
    std::vector<Token> tokens = lexer.tokenize();
    std::vector<std::string> values;
    for (size_t i = 0; i < tokens.size(); i++) {
        values.push_back(tokens[i].value);
    }
    return values;
}

// Helper to check if token types match expected
bool checkTokenTypes(const std::string& source, const std::vector<TokenType>& expected) {
    std::vector<TokenType> actual = getTokenTypes(source);
    if (actual.size() != expected.size()) {
        std::cout << "FAIL: Expected " << expected.size() << " tokens, got " << actual.size() << std::endl;
        return false;
    }
    for (size_t i = 0; i < expected.size(); i++) {
        if (actual[i] != expected[i]) {
            std::cout << "FAIL: Token " << i << " expected " << tokenTypeName(expected[i])
                      << " got " << tokenTypeName(actual[i]) << std::endl;
            return false;
        }
    }
    return true;
}

// Test numbers
void testNumbers() {
    std::cout << "Testing numbers..." << std::endl;

    // Integer
    assert(checkTokenTypes("123", {TokenType::NUMBER, TokenType::EOF_TOKEN}));

    // Float
    assert(checkTokenTypes("3.14", {TokenType::NUMBER, TokenType::EOF_TOKEN}));

    // Scientific notation
    assert(checkTokenTypes("1e10", {TokenType::NUMBER, TokenType::EOF_TOKEN}));
    assert(checkTokenTypes("1.5E-3", {TokenType::NUMBER, TokenType::EOF_TOKEN}));
    assert(checkTokenTypes("2.5e+2", {TokenType::NUMBER, TokenType::EOF_TOKEN}));

    // Number with expression
    assert(checkTokenTypes("1+2", {TokenType::NUMBER, TokenType::PLUS, TokenType::NUMBER, TokenType::EOF_TOKEN}));

    std::cout << "  Numbers: PASSED" << std::endl;
}

// Test strings
void testStrings() {
    std::cout << "Testing strings..." << std::endl;

    // Double-quoted string
    assert(checkTokenTypes("\"hello\"", {TokenType::STRING, TokenType::EOF_TOKEN}));

    // Single-quoted string
    assert(checkTokenTypes("'world'", {TokenType::STRING, TokenType::EOF_TOKEN}));

    // Empty string
    assert(checkTokenTypes("\"\"", {TokenType::STRING, TokenType::EOF_TOKEN}));

    // String with escape sequences
    std::vector<Token> tokens;
    Lexer lexer1("\"hello\\nworld\"");
    tokens = lexer1.tokenize();
    assert(tokens.size() == 2);
    assert(tokens[0].type == TokenType::STRING);
    assert(tokens[0].value == "hello\nworld");

    // String with backslash escape
    Lexer lexer2("\"hello\\\"world\"");
    tokens = lexer2.tokenize();
    assert(tokens.size() == 2);
    assert(tokens[0].type == TokenType::STRING);
    assert(tokens[0].value == "hello\"world");

    std::cout << "  Strings: PASSED" << std::endl;
}

// Test multi-line strings
void testMultiLineStrings() {
    std::cout << "Testing multi-line strings..." << std::endl;

    // Triple-quoted string
    std::string source = std::string("\"\"\"hello\nworld\"\"\"");
    std::vector<Token> tokens;
    Lexer lexer(source);
    tokens = lexer.tokenize();
    assert(tokens.size() == 2);
    assert(tokens[0].type == TokenType::STRING);
    assert(tokens[0].value.find("hello") != std::string::npos);
    assert(tokens[0].value.find("world") != std::string::npos);

    std::cout << "  Multi-line strings: PASSED" << std::endl;
}

// Test f-strings
void testFStrings() {
    std::cout << "Testing f-strings..." << std::endl;

    // Simple f-string
    assert(checkTokenTypes("f\"hello\"", {TokenType::FSTRING_TEXT, TokenType::EOF_TOKEN}));

    std::cout << "  F-strings: PASSED" << std::endl;
}

// Test keywords
void testKeywords() {
    std::cout << "Testing keywords..." << std::endl;

    // All keywords
    assert(checkTokenTypes("let", {TokenType::LET, TokenType::EOF_TOKEN}));
    assert(checkTokenTypes("const", {TokenType::CONST, TokenType::EOF_TOKEN}));
    assert(checkTokenTypes("func", {TokenType::FUNC, TokenType::EOF_TOKEN}));
    assert(checkTokenTypes("return", {TokenType::RETURN, TokenType::EOF_TOKEN}));
    assert(checkTokenTypes("if", {TokenType::IF, TokenType::EOF_TOKEN}));
    assert(checkTokenTypes("else", {TokenType::ELSE, TokenType::EOF_TOKEN}));
    assert(checkTokenTypes("while", {TokenType::WHILE, TokenType::EOF_TOKEN}));
    assert(checkTokenTypes("for", {TokenType::FOR, TokenType::EOF_TOKEN}));
    assert(checkTokenTypes("in", {TokenType::IN, TokenType::EOF_TOKEN}));
    assert(checkTokenTypes("class", {TokenType::CLASS, TokenType::EOF_TOKEN}));
    assert(checkTokenTypes("extends", {TokenType::EXTENDS, TokenType::EOF_TOKEN}));
    assert(checkTokenTypes("new", {TokenType::NEW, TokenType::EOF_TOKEN}));
    assert(checkTokenTypes("this", {TokenType::THIS, TokenType::EOF_TOKEN}));
    assert(checkTokenTypes("super", {TokenType::SUPER, TokenType::EOF_TOKEN}));
    assert(checkTokenTypes("try", {TokenType::TRY, TokenType::EOF_TOKEN}));
    assert(checkTokenTypes("catch", {TokenType::CATCH, TokenType::EOF_TOKEN}));
    assert(checkTokenTypes("throw", {TokenType::THROW, TokenType::EOF_TOKEN}));
    assert(checkTokenTypes("break", {TokenType::BREAK, TokenType::EOF_TOKEN}));
    assert(checkTokenTypes("continue", {TokenType::CONTINUE, TokenType::EOF_TOKEN}));
    assert(checkTokenTypes("switch", {TokenType::SWITCH, TokenType::EOF_TOKEN}));
    assert(checkTokenTypes("case", {TokenType::CASE, TokenType::EOF_TOKEN}));
    assert(checkTokenTypes("default", {TokenType::DEFAULT, TokenType::EOF_TOKEN}));
    assert(checkTokenTypes("import", {TokenType::IMPORT, TokenType::EOF_TOKEN}));
    assert(checkTokenTypes("export", {TokenType::EXPORT, TokenType::EOF_TOKEN}));
    assert(checkTokenTypes("async", {TokenType::ASYNC, TokenType::EOF_TOKEN}));
    assert(checkTokenTypes("await", {TokenType::AWAIT, TokenType::EOF_TOKEN}));
    assert(checkTokenTypes("true", {TokenType::BOOL_TRUE, TokenType::EOF_TOKEN}));
    assert(checkTokenTypes("false", {TokenType::BOOL_FALSE, TokenType::EOF_TOKEN}));
    assert(checkTokenTypes("null", {TokenType::NULL_LIT, TokenType::EOF_TOKEN}));

    // Identifiers (not keywords)
    assert(checkTokenTypes("myVar", {TokenType::IDENTIFIER, TokenType::EOF_TOKEN}));
    assert(checkTokenTypes("_private", {TokenType::IDENTIFIER, TokenType::EOF_TOKEN}));
    assert(checkTokenTypes("camelCase", {TokenType::IDENTIFIER, TokenType::EOF_TOKEN}));

    std::cout << "  Keywords: PASSED" << std::endl;
}

// Test operators
void testOperators() {
    std::cout << "Testing operators..." << std::endl;

    // Single character operators
    assert(checkTokenTypes("+", {TokenType::PLUS, TokenType::EOF_TOKEN}));
    assert(checkTokenTypes("-", {TokenType::MINUS, TokenType::EOF_TOKEN}));
    assert(checkTokenTypes("*", {TokenType::STAR, TokenType::EOF_TOKEN}));
    assert(checkTokenTypes("/", {TokenType::SLASH, TokenType::EOF_TOKEN}));
    assert(checkTokenTypes("%", {TokenType::PERCENT, TokenType::EOF_TOKEN}));
    assert(checkTokenTypes("=", {TokenType::EQUAL, TokenType::EOF_TOKEN}));
    assert(checkTokenTypes("!", {TokenType::NOT, TokenType::EOF_TOKEN}));
    assert(checkTokenTypes("<", {TokenType::LESS, TokenType::EOF_TOKEN}));
    assert(checkTokenTypes(">", {TokenType::GREATER, TokenType::EOF_TOKEN}));
    assert(checkTokenTypes("?", {TokenType::QUESTION, TokenType::EOF_TOKEN}));
    assert(checkTokenTypes(":", {TokenType::COLON, TokenType::EOF_TOKEN}));

    // Two character operators
    assert(checkTokenTypes("==", {TokenType::EQUAL_EQUAL, TokenType::EOF_TOKEN}));
    assert(checkTokenTypes("!=", {TokenType::NOT_EQUAL, TokenType::EOF_TOKEN}));
    assert(checkTokenTypes("<=", {TokenType::LESS_EQUAL, TokenType::EOF_TOKEN}));
    assert(checkTokenTypes(">=", {TokenType::GREATER_EQUAL, TokenType::EOF_TOKEN}));
    assert(checkTokenTypes("&&", {TokenType::AND_AND, TokenType::EOF_TOKEN}));
    assert(checkTokenTypes("||", {TokenType::OR_OR, TokenType::EOF_TOKEN}));
    assert(checkTokenTypes("??", {TokenType::NULL_COALESCE, TokenType::EOF_TOKEN}));
    assert(checkTokenTypes("?.", {TokenType::OPTIONAL_DOT, TokenType::EOF_TOKEN}));
    assert(checkTokenTypes("..", {TokenType::RANGE, TokenType::EOF_TOKEN}));
    assert(checkTokenTypes("=>", {TokenType::ARROW, TokenType::EOF_TOKEN}));
    assert(checkTokenTypes("->", {TokenType::ARROW_RIGHT, TokenType::EOF_TOKEN}));
    assert(checkTokenTypes("+=", {TokenType::PLUS_EQUAL, TokenType::EOF_TOKEN}));
    assert(checkTokenTypes("-=", {TokenType::MINUS_EQUAL, TokenType::EOF_TOKEN}));
    assert(checkTokenTypes("*=", {TokenType::STAR_EQUAL, TokenType::EOF_TOKEN}));
    assert(checkTokenTypes("/=", {TokenType::SLASH_EQUAL, TokenType::EOF_TOKEN}));
    assert(checkTokenTypes("**", {TokenType::POWER, TokenType::EOF_TOKEN}));

    // Three character operators
    assert(checkTokenTypes("...", {TokenType::SPREAD, TokenType::EOF_TOKEN}));

    // Delimiters
    assert(checkTokenTypes("(", {TokenType::LEFT_PAREN, TokenType::EOF_TOKEN}));
    assert(checkTokenTypes(")", {TokenType::RIGHT_PAREN, TokenType::EOF_TOKEN}));
    assert(checkTokenTypes("{", {TokenType::LEFT_BRACE, TokenType::EOF_TOKEN}));
    assert(checkTokenTypes("}", {TokenType::RIGHT_BRACE, TokenType::EOF_TOKEN}));
    assert(checkTokenTypes("[", {TokenType::LEFT_BRACKET, TokenType::EOF_TOKEN}));
    assert(checkTokenTypes("]", {TokenType::RIGHT_BRACKET, TokenType::EOF_TOKEN}));
    assert(checkTokenTypes(",", {TokenType::COMMA, TokenType::EOF_TOKEN}));
    assert(checkTokenTypes(";", {TokenType::SEMICOLON, TokenType::EOF_TOKEN}));
    assert(checkTokenTypes(".", {TokenType::DOT, TokenType::EOF_TOKEN}));

    std::cout << "  Operators: PASSED" << std::endl;
}

// Test comments
void testComments() {
    std::cout << "Testing comments..." << std::endl;

    // Line comment
    assert(checkTokenTypes("// this is a comment", {TokenType::EOF_TOKEN}));

    // Line comment with code after
    assert(checkTokenTypes("x // comment", {TokenType::IDENTIFIER, TokenType::EOF_TOKEN}));

    // Block comment
    assert(checkTokenTypes("/* block comment */", {TokenType::EOF_TOKEN}));

    // Block comment with code after
    assert(checkTokenTypes("x /* comment */ y", {TokenType::IDENTIFIER, TokenType::IDENTIFIER, TokenType::EOF_TOKEN}));

    // Nested comment-like syntax (not actually nested)
    assert(checkTokenTypes("/* outer /* inner */ outer */", {TokenType::EOF_TOKEN}));

    std::cout << "  Comments: PASSED" << std::endl;
}

// Test complex expressions
void testComplexExpressions() {
    std::cout << "Testing complex expressions..." << std::endl;

    // Variable declaration
    assert(checkTokenTypes("let x = 5", {
        TokenType::LET, TokenType::IDENTIFIER, TokenType::EQUAL,
        TokenType::NUMBER, TokenType::EOF_TOKEN
    }));

    // Function call
    assert(checkTokenTypes("func(a, b)", {
        TokenType::FUNC, TokenType::LEFT_PAREN, TokenType::IDENTIFIER,
        TokenType::COMMA, TokenType::IDENTIFIER, TokenType::RIGHT_PAREN,
        TokenType::EOF_TOKEN
    }));

    // Array access
    assert(checkTokenTypes("arr[0]", {
        TokenType::IDENTIFIER, TokenType::LEFT_BRACKET, TokenType::NUMBER,
        TokenType::RIGHT_BRACKET, TokenType::EOF_TOKEN
    }));

    // Object property
    assert(checkTokenTypes("obj.prop", {
        TokenType::IDENTIFIER, TokenType::DOT, TokenType::IDENTIFIER,
        TokenType::EOF_TOKEN
    }));

    // Optional chaining
    assert(checkTokenTypes("obj?.prop", {
        TokenType::IDENTIFIER, TokenType::OPTIONAL_DOT, TokenType::IDENTIFIER,
        TokenType::EOF_TOKEN
    }));

    // Null coalescing
    assert(checkTokenTypes("x ?? default", {
        TokenType::IDENTIFIER, TokenType::NULL_COALESCE, TokenType::IDENTIFIER,
        TokenType::EOF_TOKEN
    }));

    // Spread operator
    assert(checkTokenTypes("...args", {
        TokenType::SPREAD, TokenType::IDENTIFIER, TokenType::EOF_TOKEN
    }));

    // Range
    assert(checkTokenTypes("1..10", {
        TokenType::NUMBER, TokenType::RANGE, TokenType::NUMBER, TokenType::EOF_TOKEN
    }));

    // Arrow function
    assert(checkTokenTypes("=> {}", {
        TokenType::ARROW, TokenType::LEFT_BRACE, TokenType::RIGHT_BRACE,
        TokenType::EOF_TOKEN
    }));

    // Power operator
    assert(checkTokenTypes("2 ** 3", {
        TokenType::NUMBER, TokenType::POWER, TokenType::NUMBER, TokenType::EOF_TOKEN
    }));

    std::cout << "  Complex expressions: PASSED" << std::endl;
}

// Test line numbers
void testLineNumbers() {
    std::cout << "Testing line numbers..." << std::endl;

    Lexer lexer("x\ny\nz");
    std::vector<Token> tokens = lexer.tokenize();

    assert(tokens[0].line == 1);
    assert(tokens[0].value == "x");

    assert(tokens[1].line == 2);
    assert(tokens[1].value == "\\n");

    assert(tokens[2].line == 2);
    assert(tokens[2].value == "y");

    assert(tokens[3].line == 3);
    assert(tokens[3].value == "\\n");

    assert(tokens[4].line == 3);
    assert(tokens[4].value == "z");

    std::cout << "  Line numbers: PASSED" << std::endl;
}

int main() {
    std::cout << "Running Lexer Tests..." << std::endl;
    std::cout << "====================" << std::endl;

    testNumbers();
    testStrings();
    testMultiLineStrings();
    testFStrings();
    testKeywords();
    testOperators();
    testComments();
    testComplexExpressions();
    testLineNumbers();

    std::cout << "====================" << std::endl;
    std::cout << "All tests PASSED!" << std::endl;

    return 0;
}