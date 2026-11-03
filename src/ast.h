#ifndef AST_H
#define AST_H

#include<iostream>
#include<memory>
#include<stdexcept>
#include "lexer.h"

class ASTNode{
public:
    virtual ~ASTNode() = default;
    virtual int evaluate() const=0;
    virtual void print(int indent=0) const=0;
};
class NumberNode:public ASTNode{
private:
    int value;

public :
    NumberNode(int value){
        this->value=value;
    }
    int evaluate() const override{
        return value;
    }
    int getValue() const{
        return value;
    }
    void print(int indent=0) const override{
        std::cout<<std::string(indent,' ')<<"Number:"<<value<<std::endl;
    }
};
class BinaryOpNode:public ASTNode{
private:
    std::unique_ptr<ASTNode> left;
    TokenType operation;
    std::unique_ptr<ASTNode> right;

public:
    BinaryOpNode(std::unique_ptr<ASTNode> left,TokenType operation, std::unique_ptr<ASTNode> right){
        this->left=std::move(left);
        this->operation=operation;
        this->right= std::move(right);

    }
    const ASTNode& getLeft() const{
        return*left;
    }
    const ASTNode& getRight() const{
        return * right;
    }
    TokenType getOperation() const{
        return operation;
    }
    int evaluate() const override{
        int leftvalue=left->evaluate();
        int rightvalue=right->evaluate();

        switch(operation){
            case TokenType::PLUS:
                return leftvalue+rightvalue;
            case TokenType::MINUS:
                return leftvalue - rightvalue;
            case TokenType::MUL:
                return leftvalue* rightvalue;
            case TokenType::DIV:
                if(rightvalue==0){
                    throw std::runtime_error("Division by zero");
                }
                return leftvalue/rightvalue;

            default:
                throw std::runtime_error("Invalid binary operator");
        }
    }
    void print(int indent=0) const override{
        std::cout<<std::string(indent,' ')<<"Binaryop:"<<tokenTypeToString(operation)
        <<std::endl;
        left->print(indent + 2);
        right->print(indent + 2);

    }
};




#endif