#include "lexer.h"
#include <cctype>

// Simple lexer for toycompiler.
// Converts raw source into a sequence of tokens with type, lexeme, and location.

Lexer::Lexer(std::string src) : src_(std::move(src)) {}

char Lexer::peek() const {
    return (pos_ < src_.size()) ? src_[pos_] : '\0';
}

char Lexer::get() {
    if (pos_ >= src_.size()) return '\0';
    char c = src_[pos_++];
    if (c == '\n') {
        loc_.line++;
        loc_.col = 1;
    } else {
        loc_.col++;
    }
    return c;
}

void Lexer::skipWhitespace() {
    while (std::isspace(static_cast<unsigned char>(peek())))
        get();
}

std::vector<Token> Lexer::lex() {
    std::vector<Token> toks;
    while (true) {
        skipWhitespace();
        SourceLoc here = loc_;
        char c = peek();

        if (c == '\0') {
            toks.push_back({TokenType::END_OF_FILE, "", here});
            break;
        }

        // Identifiers can be letter or underscore, followed by letters/digits/underscores
        if (std::isalpha(static_cast<unsigned char>(c)) || c == '_') {
            std::string id;
            while (std::isalnum(static_cast<unsigned char>(peek())) || peek() == '_')
                id.push_back(get());
            toks.push_back({TokenType::IDENT, id, here});
            continue;
        }

        // Numbers which are sequence of digits
        if (std::isdigit(static_cast<unsigned char>(c))) {
            std::string num;
            while (std::isdigit(static_cast<unsigned char>(peek())))
                num.push_back(get());
            toks.push_back({TokenType::NUMBER, num, here});
            continue;
        }

        // Single-character tokens and fallthrough
        switch (get()) {
            case '+': toks.push_back({TokenType::PLUS, "+", here}); break;
            case '-': toks.push_back({TokenType::MINUS, "-", here}); break;
            case '*': toks.push_back({TokenType::STAR, "*", here}); break;
            case '/': toks.push_back({TokenType::SLASH, "/", here}); break;
            case '(': toks.push_back({TokenType::LPAREN, "(", here}); break;
            case ')': toks.push_back({TokenType::RPAREN, ")", here}); break;
            case ';': toks.push_back({TokenType::SEMICOLON, ";", here}); break;
            case '=': toks.push_back({TokenType::EQUALS, "=", here}); break;
            default:  toks.push_back({TokenType::UNKNOWN, std::string(1, c), here}); break;
        }
    }
    return toks;
}
