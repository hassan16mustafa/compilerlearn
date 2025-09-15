#pragma once
#include "ast.h"
#include <string>
#include <vector>

// three-address code (TAC) style IR

enum class IROp { ADD, SUB, MUL, DIV, STORE };

enum class IRValKind { TEMP, CONST, VAR };

struct IRValue {
    IRValKind kind;
    int temp = -1;            // TEMP id
    double c = 0.0;           // CONST value
    std::string var;          // VAR name

    static IRValue Temp(int t)      { IRValue v; v.kind = IRValKind::TEMP;  v.temp = t; return v; }
    static IRValue Const(double x)  { IRValue v; v.kind = IRValKind::CONST; v.c = x;   return v; }
    static IRValue Var(std::string n){ IRValue v; v.kind = IRValKind::VAR;   v.var = std::move(n); return v; }
};

struct IRInstr {
    IROp op;
    int dst = -1;          // dest temp for ADD/SUB/MUL/DIV
    IRValue a, b;          // operands (b unused for STORE)
    std::string dstVar;    // used only for STORE
};

struct IRProgram {
    std::vector<IRInstr> code;
};

// IRBuilder lowers AST into IR
class IRBuilder {
public:
    IRProgram build(const Program& p);

private:
    IRValue genExpr(const Expr* e);
    void genStmt(const Stmt* s);

    int newTemp() { return nextTemp_++; }

    int nextTemp_ = 0;
    IRProgram prog_;
};

// stringify helpers for testing and debugging
std::string toString(const IRValue& v);
std::string toString(const IRInstr& i);
std::string toString(const IRProgram& p);
