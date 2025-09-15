#pragma once
#include "token.h"
#include "ast.h"
#include <optional>
#include <string>
#include <vector>

// Holds error message and location
struct ParseError {
    std::string message;
    SourceLoc where;
};

// Recursive-descent parser
class Parser {
public:
    explicit Parser(const std::vector<Token>& toks);
    std::optional<Program> parseProgram();
    const std::vector<ParseError>& errors() const { return errors_; }

private:
    const Token& peek() const;
    const Token& prev() const;
    bool atEnd() const;
    const Token& advance();
    bool match(TokenType t);
    bool expect(TokenType t, const char* what);

    std::unique_ptr<Expr> parseExpr();
    std::unique_ptr<Expr> parseTerm();
    std::unique_ptr<Expr> parseFactor();
    std::unique_ptr<Stmt> parseStmt();

    void err(const std::string& msg, SourceLoc where);

    const std::vector<Token>& toks_;
    std::size_t i_ = 0;
    std::vector<ParseError> errors_;
};
