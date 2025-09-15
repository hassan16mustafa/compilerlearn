#include "lexer.h"
#include "parser.h"
#include "semantic.h"
#include "ir.h"
#include <cassert>
#include <iostream>
#include <vector>
#include <string>

// Parse helper for tests
static Program parseOrCrash(const std::string& src) {
    auto toks = Lexer(src).lex();
    Parser P(toks);
    auto prog = P.parseProgram();
    assert(prog.has_value());
    return std::move(*prog);
}

// Compare IR text to lines
static void expectIR(const IRProgram& ir, const std::vector<std::string>& lines) {
    std::string got = toString(ir);
    // split got by '\n'
    std::vector<std::string> gl;
    std::string cur;
    for (char c : got) {
        if (c == '\n') { gl.push_back(cur); cur.clear(); }
        else           { cur.push_back(c); }
    }
    if (!cur.empty()) gl.push_back(cur);

    assert(gl.size() == lines.size());
    for (size_t i = 0; i < lines.size(); ++i) {
        if (gl[i] != lines[i]) {
            std::cerr << "IR mismatch at line " << i
                      << "\n  expected: " << lines[i]
                      << "\n  got     : " << gl[i] << "\n";
            assert(false);
        }
    }
}

static void test_simple_two_assigns() {
    // x = 1 + 2; y = x * 3;
    auto prog = parseOrCrash("x = 1 + 2; y = x * 3;");
    SemanticAnalyzer S;
    assert(S.analyze(prog)); // must be semantically correct

    IRBuilder B;
    IRProgram ir = B.build(prog);
    expectIR(ir, {
        "t0 = ADD 1, 2",
        "STORE x, t0",
        "t1 = MUL x, 3",
        "STORE y, t1"
    });
}

static void test_paren_binding_ir() {
    // x = (1 + 2) * 3;
    auto prog = parseOrCrash("x = (1 + 2) * 3;");
    SemanticAnalyzer S;
    assert(S.analyze(prog));

    IRBuilder B;
    IRProgram ir = B.build(prog);
    expectIR(ir, {
        "t0 = ADD 1, 2",
        "t1 = MUL t0, 3",
        "STORE x, t1"
    });
}

int main() {
    test_simple_two_assigns();
    test_paren_binding_ir();
    std::cout << "All IR tests passed.\n";
    return 0;
}
