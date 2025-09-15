#include "lexer.h"
#include "parser.h"
#include "semantic.h"
#include "ir.h"
#include <iostream>

int main() {
    std::string source = "x = 1 + 2; y = x * 3;";
    std::cout << "Source: " << source << "\n\n";

    // 1) Lexing
    Lexer lexer(source);
    auto tokens = lexer.lex();
    std::cout << "Tokens:\n";
    for (auto &t : tokens){
        std::cout << toString(t.type)
                  << " \"" << t.lexeme << "\" ("
                  << t.loc.line << ":" << t.loc.col << ")\n";
    }
    std::cout << "\n";

    // 2) Parsing
    Parser parser(tokens);
    auto program = parser.parseProgram();
    if (!program.has_value()) {
        std::cerr << "Parse error!\n";
        return 1;
    }
    std::cout << "Parsing succeeded.\n";

    // 3) Semantic analysis
    SemanticAnalyzer sema;
    if (!sema.analyze(*program)) {
        std::cerr << "Semantic errors:\n";
        for (auto &e : sema.errors()) {
            std::cerr << "  " << e.message << "\n";
        }
        return 1;
    }
    std::cout << "Semantic analysis succeeded.\n";

    // 4) IR generation
    IRBuilder irb;
    IRProgram ir = irb.build(*program);
    std::cout << "\nIR:\n" << toString(ir) << "\n";

    return 0;
}
