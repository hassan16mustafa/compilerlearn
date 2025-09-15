#pragma once
#include "token.h"
#include <string>
#include <vector>

// Lexer converts raw source code into a vector of tokens.
// Handles identifiers, numbers, operators, and simple delimiters.
class Lexer {
public:
    explicit Lexer(std::string src);
    std::vector<Token> lex();

private:
    char peek() const;       // look at current character
    char get();              // consume current character
    void skipWhitespace();   // ignore spaces, tabs, newlines

    std::string src_;
    std::size_t pos_ = 0;
    SourceLoc loc_;
};
