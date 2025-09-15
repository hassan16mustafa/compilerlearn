#pragma once
#include <memory>
#include <string>
#include <vector>

// Base type for all expressions
struct Expr {
    virtual ~Expr() = default;
};

// Literal number
struct NumberExpr : Expr {
    double value;
    explicit NumberExpr(double v) : value(v) {}
};

// Variable reference
struct VarExpr : Expr {
    std::string name;
    explicit VarExpr(std::string n) : name(std::move(n)) {}
};

// Binary operator (+, -, *, /)
struct BinaryExpr : Expr {
    char op;
    std::unique_ptr<Expr> lhs, rhs;
    BinaryExpr(char o, std::unique_ptr<Expr> l, std::unique_ptr<Expr> r)
      : op(o), lhs(std::move(l)), rhs(std::move(r)) {}
};

// Base type for all statements
struct Stmt {
    virtual ~Stmt() = default;
};

// Assignment (x = expr;)
struct AssignStmt : Stmt {
    std::string name;
    std::unique_ptr<Expr> value; // fixed: was `expr`, should be `value`
    AssignStmt(std::string n, std::unique_ptr<Expr> e)
      : name(std::move(n)), value(std::move(e)) {}
};

// Program is just a list of statements
struct Program {
    std::vector<std::unique_ptr<Stmt>> stmts;
};
