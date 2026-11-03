#ifndef PARSER_H
#define PARSER_H

#include <vector>
#include <memory>
#include "lexer.h"
#include "ast.h"

class Parser{
private:
    std::vector<Token> tokens;
    size_t pos;

    Token currentToken() const;
    void advance();
    void expect(TokenType type);
    std::unique_ptr<ASTNode> expression();
    std::unique_ptr<ASTNode> term();
    std::unique_ptr<ASTNode> factor();

public:
    Parser(const std::vector<Token>& tokens);
    std::unique_ptr<ASTNode> parse();
};

#endif
