#include "ir.h"
#include <sstream>
#include <cmath>

//  printing

static std::string opToString(IROp op) {
    switch (op) {
        case IROp::ADD: return "ADD";
        case IROp::SUB: return "SUB";
        case IROp::MUL: return "MUL";
        case IROp::DIV: return "DIV";
        case IROp::STORE: return "STORE";
    }
    return "?";
}

static std::string numToString(double x) {
    // print integers without .0
    if (std::fabs(x - std::llround(x)) < 1e-12) {
        std::ostringstream oss; oss << (long long)std::llround(x); return oss.str();
    }
    std::ostringstream oss; oss << x; return oss.str();
}

std::string toString(const IRValue& v) {
    switch (v.kind) {
        case IRValKind::TEMP:  return "t" + std::to_string(v.temp);
        case IRValKind::CONST: return numToString(v.c);
        case IRValKind::VAR:   return v.var;
    }
    return "?";
}

std::string toString(const IRInstr& i) {
    std::ostringstream oss;
    if (i.op == IROp::STORE) {
        oss << "STORE " << i.dstVar << ", " << toString(i.a);
    } else {
        oss << "t" << i.dst << " = " << opToString(i.op)
            << " " << toString(i.a) << ", " << toString(i.b);
    }
    return oss.str();
}

std::string toString(const IRProgram& p) {
    std::ostringstream oss;
    for (size_t k = 0; k < p.code.size(); ++k) {
        oss << toString(p.code[k]);
        if (k + 1 < p.code.size()) oss << "\n";
    }
    return oss.str();
}

//  lowering

IRValue IRBuilder::genExpr(const Expr* e) {
    if (auto n = dynamic_cast<const NumberExpr*>(e)) {
        return IRValue::Const(n->value);
    }
    if (auto v = dynamic_cast<const VarExpr*>(e)) {
        return IRValue::Var(v->name);
    }
    if (auto b = dynamic_cast<const BinaryExpr*>(e)) {
        IRValue L = genExpr(b->lhs.get());
        IRValue R = genExpr(b->rhs.get());
        int t = newTemp();
        IROp op = IROp::ADD;
        switch (b->op) {
            case '+': op = IROp::ADD; break;
            case '-': op = IROp::SUB; break;
            case '*': op = IROp::MUL; break;
            case '/': op = IROp::DIV; break;
            default:  op = IROp::ADD; break;
        }
        prog_.code.push_back(IRInstr{op, t, L, R, {}});
        return IRValue::Temp(t);
    }
    // fallback
    return IRValue::Const(0.0);
}

void IRBuilder::genStmt(const Stmt* s) {
    if (auto a = dynamic_cast<const AssignStmt*>(s)) {
        IRValue val = genExpr(a->value.get());
        prog_.code.push_back(IRInstr{IROp::STORE, -1, val, IRValue::Const(0), a->name});
    }
}

IRProgram IRBuilder::build(const Program& p) {
    prog_.code.clear();
    nextTemp_ = 0;
    for (auto& st : p.stmts) genStmt(st.get());
    return prog_;
}
