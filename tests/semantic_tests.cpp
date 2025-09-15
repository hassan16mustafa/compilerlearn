#include "lexer.h"
#include "parser.h"
#include "semantic.h"
#include <cassert>
#include <iostream>

// Helper to parse or crash immediately (for tests)
static Program parseOrCrash(const std::string& src) {
    auto toks = Lexer(src).lex();
    Parser P(toks);
    auto prog = P.parseProgram();
    assert(prog.has_value());
    return std::move(*prog);
}

void test_good_program() {
    auto prog = parseOrCrash("x = 1; y = x + 2;");
    SemanticAnalyzer S;
    bool ok = S.analyze(prog);
    assert(ok);
    assert(S.errors().empty());
}

void test_use_before_def() {
    auto prog = parseOrCrash("y = x + 1; x = 2;");
    SemanticAnalyzer S;
    bool ok = S.analyze(prog);
    assert(!ok);
    assert(!S.errors().empty());
    std::cout << "Got error: " << S.errors()[0].message << "\n";
}

int main() {
    test_good_program();
    test_use_before_def();
    std::cout << "All semantic tests passed.\n";
    return 0;
}
