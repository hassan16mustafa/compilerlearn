#include "lexer.h"
#include <cassert>
#include <iostream>
#include <string>
#include <vector>

namespace {
    int g_total = 0;
    int g_failed = 0;

    void expect(bool cond, const char* expr, const char* file, int line) {
        ++g_total;
        if (!cond) {
            ++g_failed;
            std::cerr << "[FAIL] " << file << ":" << line << "  " << expr << "\n";
        }
    }
}
#define EXPECT(x) expect((x), #x, __FILE__, __LINE__)

static std::vector<Token> T(std::string s) {
    Lexer L(std::move(s));
    return L.lex();
}

static void check_types_lexemes(
    const std::vector<Token>& toks,
    const std::vector<std::pair<TokenType, std::string>>& expected)
{
    // ignore the final EOF in size check, we can check sepeartely
    EXPECT(toks.size() == expected.size() + 1);
    for (size_t i = 0; i < expected.size(); ++i) {
        EXPECT(toks[i].type == expected[i].first);
        EXPECT(toks[i].lexeme == expected[i].second);
    }
    EXPECT(toks.back().type == TokenType::END_OF_FILE);
}

static void test_empty_and_ws() {
    {
        auto toks = T("");
        EXPECT(toks.size() == 1);
        EXPECT(toks[0].type == TokenType::END_OF_FILE);
        EXPECT(toks[0].loc.line == 1);
        EXPECT(toks[0].loc.col  == 1);
    }
    {
        auto toks = T("   \t  \n \n");
        EXPECT(toks.size() == 1);
        EXPECT(toks[0].type == TokenType::END_OF_FILE);
        EXPECT(toks[0].loc.line == 3);
        // column after last newline is 2 because of the trailing space before EOF
        EXPECT(toks[0].loc.col  >= 1);
    }
}

static void test_simple_assignment_locations() {
    auto toks = T("x = 42;");
    // Expected sequence
    check_types_lexemes(toks, {
        {TokenType::IDENT, "x"},
        {TokenType::EQUALS, "="},
        {TokenType::NUMBER, "42"},
        {TokenType::SEMICOLON, ";"}
    });

    // Location check
    EXPECT(toks[0].loc.line == 1 && toks[0].loc.col == 1); // 'x'
    EXPECT(toks[1].loc.line == 1 && toks[1].loc.col == 3); // '='
    EXPECT(toks[2].loc.line == 1 && toks[2].loc.col == 5); // '4'
    EXPECT(toks[3].loc.line == 1 && toks[3].loc.col == 7); // ';'
}

static void test_expression_precedence_lexing() {
    auto toks = T("a + b * 3;");
    check_types_lexemes(toks, {
        {TokenType::IDENT, "a"},
        {TokenType::PLUS, "+"},
        {TokenType::IDENT, "b"},
        {TokenType::STAR, "*"},
        {TokenType::NUMBER, "3"},
        {TokenType::SEMICOLON, ";"}
    });
}

static void test_identifiers_with_underscore_and_digits() {
    auto toks = T("_foo_bar99 = 0;");
    check_types_lexemes(toks, {
        {TokenType::IDENT, "_foo_bar99"},
        {TokenType::EQUALS, "="},
        {TokenType::NUMBER, "0"},
        {TokenType::SEMICOLON, ";"}
    });
}

static void test_multiline_with_locations() {
    auto toks = T("a=1;\n  b = a + 2;\n\nc=b*(3-1);\n");

    // First line: a=1;
    EXPECT(toks[0].type == TokenType::IDENT && toks[0].lexeme == "a");
    EXPECT(toks[0].loc.line == 1 && toks[0].loc.col == 1);

    // After newline + spaces should be b = a + 2;
    size_t i = 0;
    for (; i < toks.size(); ++i) {
        if (toks[i].type == TokenType::IDENT && toks[i].lexeme == "b") break;
    }
    EXPECT(i < toks.size());
    EXPECT(toks[i].loc.line == 2);
    EXPECT(toks[i].loc.col >= 3);

    // c=b*(3-1)
    size_t j = 0;
    for (; j < toks.size(); ++j) {
        if (toks[j].type == TokenType::IDENT && toks[j].lexeme == "c") break;
    }
    EXPECT(j < toks.size());
    EXPECT(toks[j].loc.line == 4);
}

static void test_operators_and_unknowns() {
    auto toks = T("x+-*/();$@");
    check_types_lexemes(toks, {
        {TokenType::IDENT, "x"},
        {TokenType::PLUS, "+"},
        {TokenType::MINUS, "-"},
        {TokenType::STAR, "*"},
        {TokenType::SLASH, "/"},
        {TokenType::LPAREN, "("},
        {TokenType::RPAREN, ")"},
        {TokenType::SEMICOLON, ";"},
        {TokenType::UNKNOWN, "$"},
        {TokenType::UNKNOWN, "@"}
    });
}

static void test_long_identifier_stability() {
    std::string id(256, 'a'); // 256 'a's
    auto toks = T(id + "=1;");
    EXPECT(toks[0].type == TokenType::IDENT);
    EXPECT(toks[0].lexeme.size() == 256);
    EXPECT(toks[1].type == TokenType::EQUALS);
    EXPECT(toks[2].type == TokenType::NUMBER && toks[2].lexeme == "1");
    EXPECT(toks[3].type == TokenType::SEMICOLON);
    EXPECT(toks.back().type == TokenType::END_OF_FILE);
}

int main() {
    test_empty_and_ws();
    test_simple_assignment_locations();
    test_expression_precedence_lexing();
    test_identifiers_with_underscore_and_digits();
    test_multiline_with_locations();
    test_operators_and_unknowns();
    test_long_identifier_stability();

    if (g_failed == 0) {
        std::cout << "[OK] " << g_total << " checks passed.\n";
        return 0;
    }
    std::cerr << "[SUMMARY] " << g_failed << " / " << g_total << " checks failed.\n";
    return 1;
}
