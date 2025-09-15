#pragma once
#include <string>
#include <cstddef>

// Token types that are recognized by the lexer
// Identifiers, numbers, operators and delimiters for now
enum class TokenType {
    IDENT, NUMBER,
    PLUS, MINUS, STAR, SLASH,
    LPAREN, RPAREN,
    SEMICOLON, EQUALS,
    END_OF_FILE,
    UNKNOWN
};

// Source location line/column for reproting errors
struct SourceLoc {
    std::size_t line = 1;
    std::size_t col  = 1;
};

// A token is (type, lexeme string, source location).
struct Token {
    TokenType type;
    std::string lexeme;
    SourceLoc loc;
};

// Converting enum to string for debugging/printing.
inline const char* toString(TokenType t) {
    switch (t) {
        case TokenType::IDENT: return "IDENT";
        case TokenType::NUMBER: return "NUMBER";
        case TokenType::PLUS: return "PLUS";
        case TokenType::MINUS: return "MINUS";
        case TokenType::STAR: return "STAR";
        case TokenType::SLASH: return "SLASH";
        case TokenType::LPAREN: return "LPAREN";
        case TokenType::RPAREN: return "RPAREN";
        case TokenType::SEMICOLON: return "SEMICOLON";
        case TokenType::EQUALS: return "EQUALS";
        case TokenType::END_OF_FILE: return "EOF";
        default: return "UNKNOWN";
    }
}
