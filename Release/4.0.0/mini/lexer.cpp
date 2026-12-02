#include "lexer.h"
#include <cctype>
#include <stdexcept>
#include <sstream>

Lexer::Lexer(const std::string& source) : source(source), pos(0), line(1), column(1) {
    initKeywords();
}

void Lexer::initKeywords() {
    keywords["true"] = TokenType::BOOL_TRUE;
    keywords["false"] = TokenType::BOOL_FALSE;
    keywords["null"] = TokenType::NULL_LIT;
    keywords["let"] = TokenType::LET;
    keywords["const"] = TokenType::CONST;
    keywords["func"] = TokenType::FUNC;
    keywords["return"] = TokenType::RETURN;
    keywords["if"] = TokenType::IF;
    keywords["else"] = TokenType::ELSE;
    keywords["while"] = TokenType::WHILE;
    keywords["for"] = TokenType::FOR;
    keywords["in"] = TokenType::IN;
    keywords["class"] = TokenType::CLASS;
    keywords["extends"] = TokenType::EXTENDS;
    keywords["new"] = TokenType::NEW;
    keywords["this"] = TokenType::THIS;
    keywords["super"] = TokenType::SUPER;
    keywords["try"] = TokenType::TRY;
    keywords["catch"] = TokenType::CATCH;
    keywords["throw"] = TokenType::THROW;
    keywords["break"] = TokenType::BREAK;
    keywords["continue"] = TokenType::CONTINUE;
    keywords["switch"] = TokenType::SWITCH;
    keywords["case"] = TokenType::CASE;
    keywords["default"] = TokenType::DEFAULT;
    keywords["import"] = TokenType::IMPORT;
    keywords["export"] = TokenType::EXPORT;
    keywords["async"] = TokenType::ASYNC;
    keywords["await"] = TokenType::AWAIT;
}

std::vector<Token> Lexer::tokenize() {
    std::vector<Token> tokens;

    while (!isAtEnd()) {
        skipWhitespace();
        if (isAtEnd()) break;

        char c = peek();

        // Numbers
        if (isDigit(c)) {
            tokens.push_back(readNumber());
        }
        // Strings (double-quoted)
        else if (c == '"') {
            // Check for triple-quoted string
            if (pos + 2 < source.size() && source[pos + 1] == '"' && source[pos + 2] == '"') {
                tokens.push_back(readMultiLineString());
            } else {
                tokens.push_back(readString('"'));
            }
        }
        // Strings (single-quoted)
        else if (c == '\'') {
            tokens.push_back(readString('\''));
        }
        // F-strings
        else if (c == 'f' || c == 'F') {
            if (pos + 1 < source.size() && (source[pos + 1] == '"' || source[pos + 1] == '\'')) {
                tokens.push_back(readFString());
            } else {
                tokens.push_back(readIdentifier());
            }
        }
        // Identifiers and keywords
        else if (isAlpha(c)) {
            tokens.push_back(readIdentifier());
        }
        // Operators and delimiters
        else {
            int startCol = column;
            advance();

            switch (c) {
                // Single character operators
                case '+':
                    if (match('=')) tokens.push_back(Token(TokenType::PLUS_EQUAL, "+=", line, startCol));
                    else tokens.push_back(Token(TokenType::PLUS, "+", line, startCol));
                    break;
                case '-':
                    if (match('>')) tokens.push_back(Token(TokenType::ARROW_RIGHT, "->", line, startCol));
                    else if (match('=')) tokens.push_back(Token(TokenType::MINUS_EQUAL, "-=", line, startCol));
                    else tokens.push_back(Token(TokenType::MINUS, "-", line, startCol));
                    break;
                case '*':
                    if (match('=')) tokens.push_back(Token(TokenType::STAR_EQUAL, "*=", line, startCol));
                    else if (match('*')) tokens.push_back(Token(TokenType::POWER, "**", line, startCol));
                    else tokens.push_back(Token(TokenType::STAR, "*", line, startCol));
                    break;
                case '/':
                    if (match('=')) tokens.push_back(Token(TokenType::SLASH_EQUAL, "/=", line, startCol));
                    else if (match('/')) { skipComment(); continue; }
                    else if (match('*')) { skipBlockComment(); continue; }
                    else tokens.push_back(Token(TokenType::SLASH, "/", line, startCol));
                    break;
                case '%':
                    tokens.push_back(Token(TokenType::PERCENT, "%", line, startCol));
                    break;
                case '=':
                    if (match('=')) tokens.push_back(Token(TokenType::EQUAL_EQUAL, "==", line, startCol));
                    else if (match('>')) tokens.push_back(Token(TokenType::ARROW, "=>", line, startCol));
                    else tokens.push_back(Token(TokenType::EQUAL, "=", line, startCol));
                    break;
                case '!':
                    if (match('=')) tokens.push_back(Token(TokenType::NOT_EQUAL, "!=", line, startCol));
                    else tokens.push_back(Token(TokenType::NOT, "!", line, startCol));
                    break;
                case '<':
                    if (match('=')) tokens.push_back(Token(TokenType::LESS_EQUAL, "<=", line, startCol));
                    else tokens.push_back(Token(TokenType::LESS, "<", line, startCol));
                    break;
                case '>':
                    if (match('=')) tokens.push_back(Token(TokenType::GREATER_EQUAL, ">=", line, startCol));
                    else tokens.push_back(Token(TokenType::GREATER, ">", line, startCol));
                    break;
                case '&':
                    if (match('&')) tokens.push_back(Token(TokenType::AND_AND, "&&", line, startCol));
                    break;
                case '|':
                    if (match('|')) tokens.push_back(Token(TokenType::OR_OR, "||", line, startCol));
                    break;
                case '?':
                    if (match('?')) tokens.push_back(Token(TokenType::NULL_COALESCE, "??", line, startCol));
                    else if (match('.')) tokens.push_back(Token(TokenType::OPTIONAL_DOT, "?.", line, startCol));
                    else tokens.push_back(Token(TokenType::QUESTION, "?", line, startCol));
                    break;
                case '.':
                    if (match('.')) {
                        if (match('.')) tokens.push_back(Token(TokenType::SPREAD, "...", line, startCol));
                        else tokens.push_back(Token(TokenType::RANGE, "..", line, startCol));
                    } else {
                        tokens.push_back(Token(TokenType::DOT, ".", line, startCol));
                    }
                    break;
                case ':':
                    tokens.push_back(Token(TokenType::COLON, ":", line, startCol));
                    break;
                case '(':
                    tokens.push_back(Token(TokenType::LEFT_PAREN, "(", line, startCol));
                    break;
                case ')':
                    tokens.push_back(Token(TokenType::RIGHT_PAREN, ")", line, startCol));
                    break;
                case '{':
                    tokens.push_back(Token(TokenType::LEFT_BRACE, "{", line, startCol));
                    break;
                case '}':
                    tokens.push_back(Token(TokenType::RIGHT_BRACE, "}", line, startCol));
                    break;
                case '[':
                    tokens.push_back(Token(TokenType::LEFT_BRACKET, "[", line, startCol));
                    break;
                case ']':
                    tokens.push_back(Token(TokenType::RIGHT_BRACKET, "]", line, startCol));
                    break;
                case ',':
                    tokens.push_back(Token(TokenType::COMMA, ",", line, startCol));
                    break;
                case ';':
                    tokens.push_back(Token(TokenType::SEMICOLON, ";", line, startCol));
                    break;
                case '\n':
                    tokens.push_back(Token(TokenType::NEWLINE, "\\n", line, startCol));
                    line++;
                    column = 1;
                    break;
                default:
                    // Skip unknown characters
                    break;
            }
        }
    }

    tokens.push_back(Token(TokenType::EOF_TOKEN, "", line, column));
    return tokens;
}

char Lexer::peek() const {
    if (isAtEnd()) return '\0';
    return source[pos];
}

char Lexer::peekNext() const {
    if (pos + 1 >= source.size()) return '\0';
    return source[pos + 1];
}

char Lexer::advance() {
    char c = source[pos++];
    column++;
    return c;
}

bool Lexer::match(char expected) {
    if (isAtEnd()) return false;
    if (source[pos] != expected) return false;
    pos++;
    column++;
    return true;
}

bool Lexer::isAtEnd() const {
    return pos >= source.size();
}

void Lexer::skipWhitespace() {
    while (!isAtEnd()) {
        char c = peek();
        if (c == ' ' || c == '\t' || c == '\r') {
            advance();
        } else if (c == '\n') {
            advance();
            line++;
            column = 1;
        } else {
            break;
        }
    }
}

void Lexer::skipComment() {
    // Called after // or /* has been matched
    // peek() is the character after the second slash/asterisk
    while (!isAtEnd() && peek() != '\n') {
        advance();
    }
}

void Lexer::skipBlockComment() {
    // Called after /* has been matched (two chars consumed)
    while (!isAtEnd()) {
        if (peek() == '*' && peekNext() == '/') {
            advance(); // skip *
            advance(); // skip /
            return;
        }
        if (peek() == '\n') {
            line++;
            column = 1;
        }
        advance();
    }
}

Token Lexer::readNumber() {
    int startCol = column;
    std::string num;
    bool hasDot = false;
    bool hasExponent = false;

    while (!isAtEnd() && (isDigit(peek()) || peek() == '.')) {
        if (peek() == '.') {
            if (hasDot) break;
            hasDot = true;
        }
        num += advance();
    }

    // Scientific notation
    if (!isAtEnd() && (peek() == 'e' || peek() == 'E')) {
        hasExponent = true;
        num += advance();
        if (!isAtEnd() && (peek() == '+' || peek() == '-')) {
            num += advance();
        }
        while (!isAtEnd() && isDigit(peek())) {
            num += advance();
        }
    }

    return Token(TokenType::NUMBER, num, line, startCol);
}

Token Lexer::readString(char quote) {
    int startCol = column;
    advance(); // skip opening quote
    std::string str;

    while (!isAtEnd() && peek() != quote) {
        if (peek() == '\\') {
            advance(); // skip backslash
            if (isAtEnd()) break;
            char escaped = advance();
            switch (escaped) {
                case 'n': str += '\n'; break;
                case 't': str += '\t'; break;
                case 'r': str += '\r'; break;
                case '\\': str += '\\'; break;
                case '\'': str += '\''; break;
                case '"': str += '"'; break;
                case '0': str += '\0'; break;
                default: str += escaped; break;
            }
        } else if (peek() == '\n') {
            line++;
            column = 1;
            str += advance();
        } else {
            str += advance();
        }
    }

    if (!isAtEnd()) {
        advance(); // skip closing quote
    }

    return Token(TokenType::STRING, str, line, startCol);
}

Token Lexer::readMultiLineString() {
    int startCol = column;
    advance(); // skip first "
    advance(); // skip second "
    advance(); // skip third "
    std::string str;

    while (!isAtEnd()) {
        if (peek() == '"' && peekNext() == '"' && (pos + 2 < source.size() && source[pos + 2] == '"')) {
            advance(); // skip first "
            advance(); // skip second "
            advance(); // skip third "
            break;
        }
        if (peek() == '\n') {
            line++;
            column = 1;
        }
        str += advance();
    }

    return Token(TokenType::STRING, str, line, startCol);
}

Token Lexer::readFString() {
    int startCol = column;
    char quote = source[pos + 1];
    advance(); // skip f
    advance(); // skip opening quote

    // Return FSTRING_START
    Token startToken(TokenType::FSTRING_START, "f\"", line, startCol);

    // For now, we'll return a simplified version
    // The full implementation would produce multiple tokens
    // For this lexer, we'll treat f-strings as regular strings for now
    std::string str;
    while (!isAtEnd() && peek() != quote) {
        if (peek() == '\\') {
            advance();
            if (isAtEnd()) break;
            char escaped = advance();
            switch (escaped) {
                case 'n': str += '\n'; break;
                case 't': str += '\t'; break;
                case 'r': str += '\r'; break;
                case '\\': str += '\\'; break;
                case '\'': str += '\''; break;
                case '"': str += '"'; break;
                case '0': str += '\0'; break;
                default: str += escaped; break;
            }
        } else if (peek() == '\n') {
            line++;
            column = 1;
            str += advance();
        } else {
            str += advance();
        }
    }

    if (!isAtEnd()) {
        advance(); // skip closing quote
    }

    // Return the text part as FSTRING_TEXT
    return Token(TokenType::FSTRING_TEXT, str, line, startCol);
}

Token Lexer::readIdentifier() {
    int startCol = column;
    std::string id;

    while (!isAtEnd() && isAlphaNumeric(peek())) {
        id += advance();
    }

    // Check if it's a keyword
    auto it = keywords.find(id);
    if (it != keywords.end()) {
        return Token(it->second, id, line, startCol);
    }

    return Token(TokenType::IDENTIFIER, id, line, startCol);
}

bool Lexer::isDigit(char c) const {
    return c >= '0' && c <= '9';
}

bool Lexer::isAlpha(char c) const {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_';
}

bool Lexer::isAlphaNumeric(char c) const {
    return isAlpha(c) || isDigit(c);
}