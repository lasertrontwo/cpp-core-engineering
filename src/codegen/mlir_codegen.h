#ifndef MLIR_CODEGEN_H
#define MLIR_CODEGEN_H

#include<cstddef>
#include<sstream>
#include<string>
#include "../ast.h"

class MLIRGENERATOR{
private:
    std::ostringstream instructions_;
    std::size_t nextValueId_=0;

    std::string newValue();
    std::string emitExpression(const ASTNode& node);
public:
    std::string generate(const ASTNode& root);

};

#endif