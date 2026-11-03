#include "parser.h"
#include <stdexcept>

Parser::Parser(const std::vector<Token>& tokens) {
    this->tokens = tokens;
    this->pos = 0;
}

Token Parser::currentToken() const {
    return tokens[pos];
}

void Parser::advance() {
    if (pos < tokens.size() - 1) {
        pos++;
    }
}

void Parser::expect(TokenType type) {
    if (currentToken().type != type) {
        throw std::runtime_error("Unexpected token");
    }

    advance();
}
std::unique_ptr<ASTNode> Parser::parse(){
    std::unique_ptr<ASTNode> result =expression();
    if(currentToken().type!=TokenType::END){
        throw std::runtime_error("Invalid syntax after expression");

    }
    return result;
}
std::unique_ptr<ASTNode> Parser::expression() {
    std::unique_ptr<ASTNode> node = term();

    while (
        currentToken().type == TokenType::PLUS ||
        currentToken().type == TokenType::MINUS
    ) {
        TokenType operation = currentToken().type;
        advance();

        std::unique_ptr<ASTNode> right = term();

        node = std::make_unique<BinaryOpNode>(
            std::move(node),
            operation,
            std::move(right)
        );
    }

    return node;
}

std::unique_ptr<ASTNode> Parser::term() {
    std::unique_ptr<ASTNode> node = factor();

    while (
        currentToken().type == TokenType::MUL ||
        currentToken().type == TokenType::DIV
    ) {
        TokenType operation = currentToken().type;
        advance();

        std::unique_ptr<ASTNode> right = factor();

        node = std::make_unique<BinaryOpNode>(
            std::move(node),
            operation,
            std::move(right)
        );
    }

    return node;
}

std::unique_ptr<ASTNode> Parser::factor() {
    Token token = currentToken();

    if (token.type == TokenType::NUMBER) {
        advance();
        return std::make_unique<NumberNode>(token.value);
    }

    if (token.type == TokenType::LPAREN) {
        advance();

        std::unique_ptr<ASTNode> node = expression();

        expect(TokenType::RPAREN);

        return node;
    }

    throw std::runtime_error("Expected number or parenthesis");
}