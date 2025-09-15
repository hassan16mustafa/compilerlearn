#include "parser.h"
#include <cstdlib>

Parser::Parser(const std::vector<Token>& toks) : toks_(toks) {}

const Token& Parser::peek()  const { return toks_[i_]; }
const Token& Parser::prev()  const { return toks_[i_ - 1]; }
bool Parser::atEnd() const { return peek().type == TokenType::END_OF_FILE; }
const Token& Parser::advance() { if (!atEnd()) ++i_; return prev(); }

bool Parser::match(TokenType t) {
    if (peek().type == t) { advance(); return true; }
    return false;
}

bool Parser::expect(TokenType t, const char* what) {
    if (match(t)) return true;
    err(std::string("expected ") + what + ", got '" + peek().lexeme + "'", peek().loc);
    return false;
}

void Parser::err(const std::string& msg, SourceLoc where) {
    errors_.push_back({msg, where});
}

// factor := NUMBER | IDENT | '(' expr ')'
std::unique_ptr<Expr> Parser::parseFactor() {
    if (match(TokenType::NUMBER)) {
        double v = std::stod(prev().lexeme);
        return std::make_unique<NumberExpr>(v);
    }
    if (match(TokenType::IDENT)) {
        return std::make_unique<VarExpr>(prev().lexeme);
    }
    if (match(TokenType::LPAREN)) {
        auto e = parseExpr();
        expect(TokenType::RPAREN, "')'");
        return e;
    }
    err("unexpected token in factor", peek().loc);
    return std::make_unique<NumberExpr>(0.0); // dummy node
}

// term := factor (('*'|'/') factor)*
std::unique_ptr<Expr> Parser::parseTerm() {
    auto left = parseFactor();
    while (peek().type == TokenType::STAR || peek().type == TokenType::SLASH) {
        char op = (peek().type == TokenType::STAR) ? '*' : '/';
        advance();
        auto right = parseFactor();
        left = std::make_unique<BinaryExpr>(op, std::move(left), std::move(right));
    }
    return left;
}

// expr := term (('+'|'-') term)*
std::unique_ptr<Expr> Parser::parseExpr() {
    auto left = parseTerm();
    while (peek().type == TokenType::PLUS || peek().type == TokenType::MINUS) {
        char op = (peek().type == TokenType::PLUS) ? '+' : '-';
        advance();
        auto right = parseTerm();
        left = std::make_unique<BinaryExpr>(op, std::move(left), std::move(right));
    }
    return left;
}

// stmt := IDENT '=' expr ';'
std::unique_ptr<Stmt> Parser::parseStmt() {
    if (peek().type != TokenType::IDENT) {
        err("expected identifier at statement start", peek().loc);
        return nullptr;
    }
    std::string name = peek().lexeme;
    advance();
    expect(TokenType::EQUALS, "'='");
    auto rhs = parseExpr();
    expect(TokenType::SEMICOLON, "';'");
    return std::make_unique<AssignStmt>(name, std::move(rhs));
}

// program := stmt*
std::optional<Program> Parser::parseProgram() {
    Program p;
    while (!atEnd()) {
        auto s = parseStmt();
        if (!s) return std::nullopt;
        p.stmts.push_back(std::move(s));
    }
    return p;
}
