
#include <iostream>
#include <fstream>
#include <memory>
#include <vector>

#include "lexer.h"
#include "parser.h"
#include "codegen/mlir_codegen.h"

int main() {
    try {
        std::string code = "10 + 5 * 2";

        // Phase 1: Lexer
        Lexer lexer(code);
        std::vector<Token> tokens = lexer.getTokens();

        // Phase 2: Parser and AST
        Parser parser(tokens);
        std::unique_ptr<ASTNode> ast = parser.parse();

        // Existing AST interpreter
        std::cout << "Result: "
                  << ast->evaluate() << '\n';

        // Phase 3: MLIR code generation
        MLIRGENERATOR generator;
        std::string mlir = generator.generate(*ast);

        std::cout << "\nGenerated MLIR:\n"
                  << mlir;

        // Save generated MLIR to a file
        std::ofstream out("output.mlir");

        if (!out) {
            throw std::runtime_error(
                "Cannot open output.mlir"
            );
        }

        out << mlir;

        std::cout << "Saved to output.mlir\n";
    }
    catch (const std::exception& error) {
        std::cerr << "Error: "
                  << error.what() << '\n';
        return 1;
    }

    return 0;
}
