#include "../lexer.h"
#include "../token.h"
#include <iostream>

int main() {
    // The C++ literal "\"hello\\\"world\"" decodes to the source: "hello\"world"
    std::string source = "\"hello\\\"world\"";
    std::cout << "Source bytes: ";
    for (size_t i = 0; i < source.size(); i++) {
        std::cout << (int)(unsigned char)source[i] << " ";
    }
    std::cout << std::endl;
    std::cout << "Source: " << source << std::endl;

    Lexer lexer(source);
    std::vector<Token> tokens = lexer.tokenize();
    std::cout << "Token count: " << tokens.size() << std::endl;
    for (size_t i = 0; i < tokens.size(); i++) {
        std::cout << "Token " << i << ": type=" << tokenTypeName(tokens[i].type)
                  << " value=\"" << tokens[i].value << "\"" << std::endl;
    }
    return 0;
}