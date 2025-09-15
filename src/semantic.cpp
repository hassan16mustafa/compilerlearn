#include "semantic.h"
#include <iostream>

bool SemanticAnalyzer::checkExpr(const Expr* e) {
    if (auto num = dynamic_cast<const NumberExpr*>(e)) {
        return true; // numbers are always valid
    }
    if (auto var = dynamic_cast<const VarExpr*>(e)) {
        if (!defined_[var->name]) {
            SemanticError err;
            err.message = "use of undefined variable '" + var->name + "'";
            err.where = {}; // placeholder until we hook locations
            errors_.push_back(err);
            return false;
        }
        return true;
    }
    if (auto bin = dynamic_cast<const BinaryExpr*>(e)) {
        bool okL = checkExpr(bin->lhs.get());
        bool okR = checkExpr(bin->rhs.get());
        return okL && okR;
    }
    return true;
}

bool SemanticAnalyzer::checkStmt(const Stmt* s) {
    if (auto asn = dynamic_cast<const AssignStmt*>(s)) {
        bool ok = checkExpr(asn->value.get());
        defined_[asn->name] = true; // assignment defines variable
        return ok;
    }
    return true;
}

bool SemanticAnalyzer::analyze(const Program& prog) {
    errors_.clear();
    defined_.clear();
    bool allGood = true;
    for (auto& stmt : prog.stmts) {
        if (!checkStmt(stmt.get())) allGood = false;
    }
    return allGood;
}
