#include "lexer.h"
#include "parser.h"
#include "ast.h"
#include <cassert>
#include <iostream>

// Helper to lex a string quickly
static std::vector<Token> L(const std::string& s) { return Lexer(s).lex(); }

void test_simple_program() {
    auto toks = L("x = 1 + 2*3; y = x - 4;");
    Parser P(toks);
    auto prog = P.parseProgram();
    assert(prog.has_value());
    assert(prog->stmts.size() == 2);

    auto* s0 = dynamic_cast<AssignStmt*>(prog->stmts[0].get());
    auto* s1 = dynamic_cast<AssignStmt*>(prog->stmts[1].get());
    assert(s0 && s1);
    assert(s0->name == "x");
    assert(s1->name == "y");

    auto* b0 = dynamic_cast<BinaryExpr*>(s0->value.get());
    assert(b0 && b0->op == '+');
    auto* mul = dynamic_cast<BinaryExpr*>(b0->rhs.get());
    assert(mul && mul->op == '*');

    auto* b1 = dynamic_cast<BinaryExpr*>(s1->value.get());
    assert(b1 && b1->op == '-');
    assert(dynamic_cast<VarExpr*>(b1->lhs.get()));
    assert(dynamic_cast<NumberExpr*>(b1->rhs.get()));
}

void test_paren_binding() {
    auto toks = L("x = (1 + 2) * 3;");
    Parser P(toks);
    auto prog = P.parseProgram();
    assert(prog.has_value() && prog->stmts.size() == 1);

    auto* s = dynamic_cast<AssignStmt*>(prog->stmts[0].get());
    auto* top = dynamic_cast<BinaryExpr*>(s->value.get());
    assert(top && top->op == '*');
    auto* left = dynamic_cast<BinaryExpr*>(top->lhs.get());
    assert(left && left->op == '+');
}

void test_parse_error() {
    auto toks = L("= 1 + ;"); // bad start
    Parser P(toks);
    auto prog = P.parseProgram();
    assert(!prog.has_value());
    assert(!P.errors().empty());
}

int main() {
    test_simple_program();
    test_paren_binding();
    test_parse_error();
    std::cout << "All parser tests passed.\n";
    return 0;
}
