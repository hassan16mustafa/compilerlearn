#pragma once
#include "ast.h"
#include "token.h"
#include <string>
#include <unordered_map>
#include <vector>

// A semantic error with message and location in source
struct SemanticError {
    std::string message;
    SourceLoc where;
};

// SemanticAnalyzer walks the AST and checks:
//  variables must be defined before use and builds a  symbol table
class SemanticAnalyzer {
public:
    bool analyze(const Program& prog);
    const std::vector<SemanticError>& errors() const { return errors_; }

private:
    bool checkExpr(const Expr* e);
    bool checkStmt(const Stmt* s);

    std::unordered_map<std::string, bool> defined_; // symbol table
    std::vector<SemanticError> errors_;
};
