#ifndef LEXER_H
#define LEXER_H

#include<string>
#include <vector>

enum class TokenType{
    NUMBER,
    PLUS,
    MINUS,
    MUL,
    DIV,
    LPAREN,
    RPAREN,
    END,

};

struct Token{
    TokenType type;
    int value;
    Token(TokenType type,int value=0);
};

class Lexer{
private:
    std::string text;
    size_t pos;
    char currentchar;

    void advance();
    int makenumber();

public:
    Lexer(const std::string& input);
    std::vector<Token> getTokens();
};

std::string tokenTypeToString(TokenType type);

#endif