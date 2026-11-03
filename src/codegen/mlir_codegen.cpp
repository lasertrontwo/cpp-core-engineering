
#include "mlir_codegen.h"
#include <stdexcept>


std::string MLIRGENERATOR::newValue() {
    return "%v" + std::to_string(nextValueId_++);
}


std::string MLIRGENERATOR::emitExpression(const ASTNode& node) {

    
    if (const auto* number =
            dynamic_cast<const NumberNode*>(&node)) {

        std::string result = newValue();

        instructions_
            << "    " << result
            << " = arith.constant "
            << number->getValue()
            << " : i32\n";

        return result;
    }

    // Case 2: Binary operation node
    if (const auto* binary =
            dynamic_cast<const BinaryOpNode*>(&node)) {

        // Generate code for both children
        std::string lhs = emitExpression(binary->getLeft());
        std::string rhs = emitExpression(binary->getRight());

        std::string operation;

        switch (binary->getOperation()) {
            case TokenType::PLUS:
                operation = "arith.addi";
                break;

            case TokenType::MINUS:
                operation = "arith.subi";
                break;

            case TokenType::MUL:
                operation = "arith.muli";
                break;

            case TokenType::DIV:
                operation = "arith.divsi";
                break;

            default:
                throw std::runtime_error(
                    "Unsupported binary operator in MLIR generator"
                );
        }

        std::string result = newValue();

        instructions_
            << "    " << result
            << " = " << operation
            << " " << lhs << ", " << rhs
            << " : i32\n";

        return result;
    }

    throw std::runtime_error(
        "Unsupported AST node in MLIR generator"
    );
}

// Create a complete MLIR module
std::string MLIRGENERATOR::generate(const ASTNode& root) {

    // Reset generator state
    instructions_.str("");
    instructions_.clear();
    nextValueId_ = 0;

    // Generate instructions from the AST
    std::string result = emitExpression(root);

    std::ostringstream module;

    module << "module {\n"
           << "  func.func @calculate() -> i32 {\n"
           << instructions_.str()
           << "    func.return " << result << " : i32\n"
           << "  }\n"
           << "}\n";

    return module.str();
}
